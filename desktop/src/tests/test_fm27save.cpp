// FM27 save games: the visibility rules of Fm27SaveImport and the small
// parsers of Fm27Save. A real save is optional: set FM27_TEST_SAVE to a copy
// of one to also run the end-to-end import (the file is only read).

#include "core/Database.h"
#include "core/Fm27Save.h"
#include "core/Fm27SaveClubs.h"
#include "core/Fm27SaveFamily.h"
#include "core/Fm27SaveImport.h"
#include "core/HtmlImporter.h"
#include "core/Utils.h"

#include <QElapsedTimer>
#include <QRegularExpression>
#include <QTemporaryDir>
#include <QtTest>
#include <QScopeGuard>

#include <cstring>

using namespace fm;
using namespace fm::fm27save;

namespace {

void putU32(QByteArray *out, quint32 v)
{
    char b[4];
    std::memcpy(b, &v, 4);
    out->append(b, 4);
}

void putName(QByteArray *out, const QByteArray &name)
{
    putU32(out, quint32(name.size()));
    out->append(name);
}

// A minimal counted club table as fmsave's ClubTableLayout describes it:
// one club without and one with a full finance record, whose last block is
// lastFinanceBlock bytes long (67 in FM27 27.0, 72 since 27.1).
QByteArray clubTable(int lastFinanceBlock)
{
    struct Club {
        QByteArray name, shortName;
        bool fullFinance;
        quint32 teamId;
        quint32 uniqueId;
    };
    const Club clubs[] = {{"First Club", "First", false, 1001, 7001},
                          {"Second Club", "Second", true, 1002, 7002}};
    // The table header (u32 row count, a zero byte) ends the first club's
    // 12-byte record head; each later club's head is the footer before it.
    QByteArray db(64 + 7, '\0');
    putU32(&db, 2);
    db.append('\0');
    for (quint32 ordinal = 0; ordinal < 2; ++ordinal) {
        const Club &c = clubs[ordinal];
        const qsizetype body = db.size();
        db.append('\0'); // ordinary variant (also the record's zero byte)
        putU32(&db, 1); // nation
        db.append("\xff\xff\xff\xff", 4);
        putU32(&db, 1); // FA nation
        putU32(&db, 1); // nation copy
        db.append(QByteArray(27 - (db.size() - body), '\0'));
        putName(&db, c.name);
        putName(&db, c.shortName);
        db.append(QByteArray(8, '\0'));
        db.append('\0'); // no 4-byte entries
        if (!c.fullFinance) {
            db.append('\0');
            db.append(QByteArray(45, '\0'));
        } else {
            db.append('\1');
            db.append(QByteArray(66, '\0'));
            for (int i = 0; i < 4; ++i) {
                db.append(QByteArray(235, '\0'));
                db.append(QByteArray(2, '\0')); // two empty 8-byte lists
            }
            db.append(QByteArray(67, '\0'));
            db.append('\0'); // 230-byte entries
            putU32(&db, 0);   // 49-byte entries
            db.append(QByteArray(71, '\0'));
            db.append('\0'); // 19-byte entries
            db.append(QByteArray(lastFinanceBlock, '\0'));
        }
        // Team list: no 25- or 12-byte entries, 9 filler bytes (the last
        // codes the gender), one team, no affiliates, the remaining lists empty.
        db.append(QByteArray(2, '\0'));
        db.append(QByteArray(9, '\0'));
        db.append('\1');
        putU32(&db, c.teamId);
        db.append('\0');
        db.append(QByteArray(6, '\0'));
        db.append('\0');
        db.append(QByteArray(2, '\0'));
        // Footer: ordinal, Unique ID twice (the next club's index, uid, uid copy).
        putU32(&db, ordinal);
        putU32(&db, c.uniqueId);
        putU32(&db, c.uniqueId);
    }
    db.append(QByteArray(64, '\0'));
    return db;
}

SavePlayer makePlayer(quint32 uniqueId, quint32 pindex, const QString &name, quint32 clubUid,
                      const QString &club, int value)
{
    SavePlayer p;
    p.uid = uniqueId - 1;
    p.uniqueId = uniqueId;
    p.pindex = pindex;
    p.personFound = true;
    p.name = name;
    p.age = 24;
    p.clubUid = clubUid;
    p.fieldingClubUid = clubUid;
    p.clubShortName = club;
    p.positions.fill(1);
    p.positions[PosMC] = 20;
    p.attributes.fill(uint8_t(value));
    p.leftFoot = 12;
    p.rightFoot = 20;
    p.heightCm = 180;
    p.nationId = 145;
    return p;
}

QByteArray fogSection(const QList<QPair<quint32, int>> &entries)
{
    QByteArray b("\x03\x01" "tad.", 6);
    b.append(QByteArray(11, '\0'));
    const quint32 count = quint32(entries.size());
    b.append(reinterpret_cast<const char *>(&count), 4);
    for (const auto &[pindex, knowledge] : entries) {
        b.append(char(knowledge));
        const quint32 reference = pindex + 1;
        b.append(reinterpret_cast<const char *>(&reference), 4);
    }
    return b;
}

int column(const ImportTable &table, const QString &name)
{
    return int(table.headers.indexOf(name));
}

} // namespace

class TestFm27Save : public QObject {
    Q_OBJECT

private slots:
    void personalityLabelsAndVisibility()
    {
        SavePlayer p = makePlayer(100, 1, QStringLiteral("Prospect"), 500,
                                  QStringLiteral("Home FC"), 12);
        QVERIFY(Fm27SaveImport::personalityText(p).isEmpty());
        p.personality.fill(10);
        QCOMPARE(Fm27SaveImport::personalityText(p), QStringLiteral("Balanced"));
        p.personality[Professionalism] = 20;
        QCOMPARE(Fm27SaveImport::personalityText(p), QStringLiteral("Model Professional"));
        p.age = 18;
        QCOMPARE(Fm27SaveImport::personalityText(p), QStringLiteral("Professional"));
        p.personality.fill(16);
        p.attributes[Determination] = 16;
        QCOMPARE(Fm27SaveImport::personalityText(p), QStringLiteral("Model Citizen"));
        p.personality.fill(10);
        p.personality[Professionalism] = 1;
        p.attributes[Determination] = 5;
        QVERIFY(Fm27SaveImport::personalityText(p).isEmpty()); // negative-label flag unknown
        Player existing;
        existing.personality = QStringLiteral("Resolute");
        HtmlImporter::applyColumn(existing, QStringLiteral("Personality"), {});
        QCOMPARE(existing.personality, QStringLiteral("Resolute"));
        p.personality.fill(10);
        p.personality[Professionalism] = 18;
        p.attributes[Determination] = 12;
        SaveData save;
        save.clubName = QStringLiteral("Home FC");
        save.players = {p};
        p.uniqueId = 101;
        p.pindex = 2;
        p.clubUid = p.fieldingClubUid = 600;
        p.clubShortName = QStringLiteral("Away FC");
        p.worldReputation = 9000;
        save.players.append(p);
        ImportTable table;
        Fm27SaveImport::buildTable(save, {true}, &table);
        const int col = column(table, QStringLiteral("Personality"));
        QCOMPARE(table.rows.size(), 2);
        QCOMPARE(table.rows[0][col], QStringLiteral("Professional"));
        QVERIFY(table.rows[1][col].isEmpty()); // fame does not reveal personality
        save.knowledgeByPindex.insert(2, 100);
        Fm27SaveImport::buildTable(save, {true}, &table);
        QCOMPARE(table.rows[1][col], QStringLiteral("Professional"));
        save.knowledgeByPindex.clear();
        Fm27SaveImport::buildTable(save, {false}, &table);
        QCOMPARE(table.rows[1][col], QStringLiteral("Professional"));
    }

    void saveFamily()
    {
        using namespace fm::Fm27SaveFamily;
        QCOMPARE(baseName(QStringLiteral("/g/Career (v02).fm")), QStringLiteral("Career"));
        QCOMPARE(baseName(QStringLiteral("/g/A - B -  Versuch D.fm")),
                 QStringLiteral("A - B -  Versuch D"));
        QVERIFY(baseName(QStringLiteral("/g/config.xml")).isEmpty());
        QVERIFY(belongsTo(QStringLiteral("Career (v13).fm"), QStringLiteral("Career")));
        QVERIFY(!belongsTo(QStringLiteral("Career 2.fm"), QStringLiteral("Career")));
        QVERIFY(!belongsTo(QStringLiteral("last save overwrite backup.fm"),
                           QStringLiteral("Career")));

        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const auto write = [&dir](const QString &name, const QDateTime &time) {
            QFile file(dir.filePath(name));
            QVERIFY(file.open(QIODevice::WriteOnly));
            file.write("x");
            // Flush first: a write still buffered at close would stamp the
            // file with the current time again and undo the order below.
            QVERIFY(file.flush());
            QVERIFY(file.setFileTime(time, QFileDevice::FileModificationTime));
        };
        const QDateTime base = QDateTime::currentDateTime().addDays(-1);
        write(QStringLiteral("Career.fm"), base);
        write(QStringLiteral("Career (v02).fm"), base.addSecs(60));
        write(QStringLiteral("Career (v03).fm"), base.addSecs(-60));
        write(QStringLiteral("Other.fm"), base.addSecs(600));
        const Member newestMember = newest(dir.filePath(QStringLiteral("Career.fm")));
        QCOMPARE(QFileInfo(newestMember.path).fileName(), QStringLiteral("Career (v02).fm"));
        QVERIFY(newest(dir.filePath(QStringLiteral("Missing.fm"))).path.isEmpty());
    }

    void fogOfWar()
    {
        QHash<quint32, int> knowledge;
        QVERIFY(parseFogOfWar(fogSection({{17867, 97}, {68506, 76}}), &knowledge));
        QCOMPARE(knowledge.size(), 2);
        QCOMPARE(knowledge.value(17867), 97);
        QCOMPARE(knowledge.value(68506), 76);
        // The count must fill the section exactly.
        QByteArray truncated = fogSection({{1, 50}});
        truncated.chop(1);
        QVERIFY(!parseFogOfWar(truncated, &knowledge));
        QVERIFY(!parseFogOfWar(QByteArray("nonsense"), &knowledge));
        // A damaged entry drops the whole block: no half-filled table.
        knowledge.clear();
        QByteArray damaged = fogSection({{17867, 97}, {68506, 120}});
        QVERIFY(!parseFogOfWar(damaged, &knowledge));
        QVERIFY(knowledge.isEmpty());
        // ... and a failed read does not leave an earlier table behind.
        QVERIFY(parseFogOfWar(fogSection({{17867, 97}}), &knowledge));
        QVERIFY(!parseFogOfWar(damaged, &knowledge));
        QVERIFY(knowledge.isEmpty());
    }

    // Issue #48: a regen in a reused slot carries a high id, which becomes
    // the floor of the next record and hid that player's Unique ID.
    void closingHeaderAfterRegen()
    {
        const auto header = [](quint32 pindex, quint32 uid) {
            QByteArray bytes(32, '\x00');
            const quint32 values[3] = {pindex + 1, uid, uid};
            std::memcpy(bytes.data() + 10, values, sizeof values);
            return bytes;
        };
        const QByteArray db = header(64619, 2000169043u);
        const qint64 end = db.size();

        // Ordered neighbours: floor < id <= ceiling.
        auto hit = closingHeader(db, 64619, 0, end, 2000169039u, 2000169043u);
        QVERIFY(hit);
        QCOMPARE(hit->first, qint64(10));
        QCOMPARE(hit->second, 2000169043u);
        QVERIFY(!closingHeader(db, 64619, 0, end, 2000169043u, 2000169050u));
        QVERIFY(!closingHeader(db, 64619, 0, end, 2000169000u, 2000169042u));

        // The previous record is a regen: its high id is the floor here.
        hit = closingHeader(db, 64619, 0, end, 2002083722u, 2000169043u);
        QVERIFY(hit);
        QCOMPARE(hit->second, 2000169043u);
        // The ceiling still applies.
        QVERIFY(!closingHeader(db, 64619, 0, end, 2002083722u, 2000169042u));
        // Another pindex does not match.
        QVERIFY(!closingHeader(db, 64620, 0, end, 2002083722u, 2000169043u));
        // Two candidates stay ambiguous.
        const QByteArray twice = db + header(64619, 2000169041u);
        QVERIFY(!closingHeader(twice, 64619, 0, twice.size(), 2002083722u, 2000169043u));
    }

    void clubTableLayouts_data()
    {
        QTest::addColumn<int>("lastFinanceBlock");
        QTest::newRow("27.0") << 67;
        QTest::newRow("27.1") << 72;
    }

    void clubTableLayouts()
    {
        QFETCH(int, lastFinanceBlock);
        ClubTeams teams;
        QString error;
        QVERIFY2(readClubTeams(clubTable(lastFinanceBlock), &teams, &error), qPrintable(error));
        QCOMPARE(teams.clubs.size(), 2);
        QCOMPARE(teams.clubs[1].name, QStringLiteral("Second Club"));
        QCOMPARE(teams.clubs[1].shortName, QStringLiteral("Second"));
        QCOMPARE(teams.clubs[1].uniqueId, 7002u);
        const ClubInfo *second = teams.clubForTeam(1002);
        QVERIFY(second);
        QCOMPARE(second->uniqueId, 7002u);
        // An unknown layout is refused rather than read wrongly.
        QVERIFY(!readClubTeams(clubTable(lastFinanceBlock + 3), &teams, &error));
    }

    void positionText_data()
    {
        QTest::addColumn<QList<int>>("good"); // indexes rated 15+
        QTest::addColumn<QString>("text");
        QTest::newRow("striker") << QList<int>{PosST} << QStringLiteral("ST (C)");
        QTest::newRow("full back") << QList<int>{PosDC, PosDR, PosWBR} << QStringLiteral("D (RC), WB (R)");
        QTest::newRow("joined") << QList<int>{PosDL, PosWBL} << QStringLiteral("D/WB (L)");
        QTest::newRow("dm and m") << QList<int>{PosDM, PosMC} << QStringLiteral("DM, M (C)");
        QTest::newRow("three joined") << QList<int>{PosDR, PosWBR, PosMR} << QStringLiteral("D/WB/M (R)");
        QTest::newRow("st stays apart") << QList<int>{PosAMC, PosST} << QStringLiteral("AM (C), ST (C)");
        QTest::newRow("wide") << QList<int>{PosML, PosAML, PosAMC, PosAMR, PosST}
                              << QStringLiteral("M (L), AM (RLC), ST (C)");
        QTest::newRow("keeper") << QList<int>{PosGK} << QStringLiteral("GK");
    }

    void positionText()
    {
        QFETCH(QList<int>, good);
        QFETCH(QString, text);
        std::array<uint8_t, 15> ratings;
        ratings.fill(10);
        for (int index : good)
            ratings[size_t(index)] = 17;
        QCOMPARE(Fm27SaveImport::positionText(ratings), text);
    }

    void feet()
    {
        QCOMPARE(Fm27SaveImport::footText(20), QStringLiteral("Very Strong"));
        QCOMPARE(Fm27SaveImport::footText(15), QStringLiteral("Strong"));
        QCOMPARE(Fm27SaveImport::footText(12), QStringLiteral("Fairly Strong"));
        QCOMPARE(Fm27SaveImport::footText(10), QStringLiteral("Reasonable"));
        QCOMPARE(Fm27SaveImport::footText(6), QStringLiteral("Weak"));
        QCOMPARE(Fm27SaveImport::footText(2), QStringLiteral("Very Weak"));
        QCOMPARE(Fm27SaveImport::nationCode(145), QStringLiteral("GER"));
        QCOMPARE(Fm27SaveImport::nationCode(99999), QString());
    }

    // The analyzer's ranges hold the true value, are stable, and do not give
    // it away by always sitting in the middle.
    void ranges()
    {
        int centred = 0, total = 0;
        QSet<int> offsets;
        for (quint32 id = 1000; id < 1400; ++id) {
            for (int attr = 0; attr < 5; ++attr) {
                for (int width = 1; width <= 5; ++width) {
                    const int value = 1 + int((id + quint32(attr)) % 20);
                    const auto [lo, hi] = Fm27SaveImport::drawRange(id, attr, value, width);
                    QVERIFY(lo >= 1 && hi <= 20 && lo <= value && value <= hi);
                    QCOMPARE(hi - lo, width);
                    QCOMPARE(Fm27SaveImport::drawRange(id, attr, value, width), std::make_pair(lo, hi));
                    if (value > 5 && value < 15) {
                        ++total;
                        offsets.insert(value - lo);
                        if (2 * value == lo + hi)
                            ++centred;
                    }
                }
            }
        }
        QVERIFY(offsets.size() == 6); // the true value appears at every place 0..5
        QVERIFY(centred < total / 3);
        QCOMPARE(Fm27SaveImport::drawRange(1, 1, 12, 0), std::make_pair(12, 12));
        QCOMPARE(Fm27SaveImport::rangedAttributeCount(100), 0);
        QCOMPARE(Fm27SaveImport::rangedAttributeCount(78), 0);
        QVERIFY(Fm27SaveImport::rangedAttributeCount(58) >= 18);
        QVERIFY(Fm27SaveImport::rangedAttributeCount(76) <= 12);
        QVERIFY(Fm27SaveImport::rangedAttributeCount(60) >= Fm27SaveImport::rangedAttributeCount(70));
    }

    void visibility()
    {
        SaveData save;
        save.clubName = QStringLiteral("Home FC");
        save.players = {
            makePlayer(10, 1, QStringLiteral("Own Player"), 500, QStringLiteral("Home FC"), 50 / 5),
            makePlayer(11, 2, QStringLiteral("Famous Player"), 600, QStringLiteral("Away FC"), 15),
            makePlayer(12, 3, QStringLiteral("Scouted Player"), 600, QStringLiteral("Away FC"), 14),
            makePlayer(13, 4, QStringLiteral("Partly Scouted"), 600, QStringLiteral("Away FC"), 12),
            makePlayer(14, 5, QStringLiteral("Barely Known"), 600, QStringLiteral("Away FC"), 11),
            makePlayer(15, 6, QStringLiteral("Unknown Player"), 600, QStringLiteral("Away FC"), 9),
            makePlayer(16, 7, QStringLiteral("Free Agent"), 0, QString(), 9),
            makePlayer(17, 8, QStringLiteral("Reserve Player"), 501, QStringLiteral("Home FC II"), 9),
        };
        save.players.append(makePlayer(18, 9, QStringLiteral("Famous Woman"), 700,
                                       QStringLiteral("Away FC Women"), 15));
        save.players[8].worldReputation = 9000;
        save.players[8].women = true; // a men's career leaves women's clubs out
        save.players[0].weeklyWage = 10000;
        save.players[0].transferValue = 2000000;
        save.players[0].squadStatus = 3;
        save.players[0].averageRating = 7.1375;
        save.players[2].weeklyWage = 50000; // a scouted player's wage shows as a range
        save.players[2].squadStatus = 1;
        save.players[1].worldReputation = 8000;
        save.players[7].fieldingClubUid = 500; // reserve side fielded by the user's club
        save.knowledgeByPindex = {{3, 95}, {4, 62}, {5, 40}};
        save.gameDate = QDate(2026, 9, 14);

        ImportTable table;
        Fm27SaveImport::buildTable(save, {true}, &table);
        QCOMPARE(table.naturalPositionsByUid.value(QStringLiteral("10")),
                 QStringList{QStringLiteral("M (C)")});
        QVERIFY(table.naturalPositionsByUid.contains(QStringLiteral("12")));
        QVERIFY(!table.naturalPositionsByUid.contains(QStringLiteral("13")));
        // The save's date and the scouted players go to the import history.
        QCOMPARE(table.gameDate, QDate(2026, 9, 14));
        QCOMPARE(table.knownUids, (QStringList{QStringLiteral("12"), QStringLiteral("13")}));
        QStringList names;
        for (const QStringList &row : table.rows)
            names << row.at(column(table, QStringLiteral("Player")));
        QCOMPARE(names, (QStringList{QStringLiteral("Own Player"), QStringLiteral("Famous Player"),
                                     QStringLiteral("Scouted Player"), QStringLiteral("Partly Scouted"),
                                     QStringLiteral("Barely Known"), QStringLiteral("Unknown Player"),
                                     QStringLiteral("Reserve Player")}));

        // No hidden value has a column.
        for (const char *hidden : {"Consistency", "Dirtiness", "Important Matches", "Injury Proneness",
                                   "Versatility", "Current Ability", "Potential Ability", "CA", "PA"})
            QVERIFY2(!table.headers.contains(QString::fromLatin1(hidden)), hidden);
        QCOMPARE(table.headers.size(), 14 + 47);
        QCOMPARE(table.rows.at(0).at(column(table, QStringLiteral("Wage"))), QStringLiteral("€12K p/w"));
        QCOMPARE(table.rows.at(0).at(column(table, QStringLiteral("Playing Time"))),
                 QStringLiteral("Regular Starter"));
        {
            // The valuation is a range around the true value (€2.33M).
            const QString value = table.rows.at(0).at(column(table, QStringLiteral("Transfer Value")));
            const QStringList parts = value.split(QStringLiteral(" - "));
            QCOMPARE(parts.size(), 2);
            QVERIFY(valueToFloat(parts[0]) <= 2.33e6 && valueToFloat(parts[1]) >= 2.32e6);
        }
        QCOMPARE(table.rows.at(0).at(column(table, QStringLiteral("Rating"))), QStringLiteral("7.14"));
        {
            // A scouted player's wage shows as a range around the true €58.2K.
            QString wage = table.rows.at(2).at(column(table, QStringLiteral("Wage")));
            QVERIFY(wage.endsWith(QStringLiteral(" p/w")));
            wage.chop(4);
            const QStringList parts = wage.split(QStringLiteral(" - "));
            QCOMPARE(parts.size(), 2);
            QVERIFY(valueToFloat(parts[0]) <= 58.3e3 && valueToFloat(parts[1]) >= 58.1e3);
        }
        QCOMPARE(table.rows.at(2).at(column(table, QStringLiteral("Playing Time"))),
                 QStringLiteral("Star Player"));

        const QRegularExpression range(QStringLiteral("^(\\d+)-(\\d+)$"));
        const auto countRanges = [&](const QStringList &row) {
            int ranges = 0;
            for (int c = 13; c < row.size(); ++c) {
                const auto m = range.match(row.at(c));
                if (m.hasMatch()) {
                    ++ranges;
                    const int lo = m.captured(1).toInt(), hi = m.captured(2).toInt();
                    if (lo > 12 || hi < 12)
                        return -1; // the range must hold the true value (12)
                }
            }
            return ranges;
        };
        QCOMPARE(countRanges(table.rows.at(0)), 0);
        QCOMPARE(countRanges(table.rows.at(2)), 0);
        QCOMPARE(countRanges(table.rows.at(3)), Fm27SaveImport::rangedAttributeCount(62));
        // Prior knowledge and no scouting: every attribute as a range, 2-4
        // and 4-7 wide, holding the true value.
        const auto widths = [&](const QStringList &row, int value) {
            QSet<int> seen;
            for (int c = 14; c < row.size(); ++c) {
                const auto m = range.match(row.at(c));
                if (!m.hasMatch())
                    return QSet<int>{-1};
                const int lo = m.captured(1).toInt(), hi = m.captured(2).toInt();
                if (lo > value || hi < value)
                    return QSet<int>{-2};
                seen.insert(hi - lo);
            }
            return seen;
        };
        for (const int w : widths(table.rows.at(4), 11))
            QVERIFY2(w >= 2 && w <= 4, qPrintable(QString::number(w)));
        for (const int w : widths(table.rows.at(5), 9))
            QVERIFY2(w >= 4 && w <= 7, qPrintable(QString::number(w)));
        QCOMPARE(Fm27SaveImport::rangedAttributeCount(40), 47);
        QCOMPARE(Fm27SaveImport::rangedAttributeCount(-1), 47);
        QCOMPARE(table.rows.at(0).at(column(table, QStringLiteral("Unique ID"))), QStringLiteral("10"));
        QCOMPARE(table.rows.at(0).at(column(table, QStringLiteral("Nation"))), QStringLiteral("GER"));
        QCOMPARE(table.rows.at(0).at(column(table, QStringLiteral("Height"))), QStringLiteral("180 cm"));
        QCOMPARE(table.rows.at(0).at(column(table, QStringLiteral("Position"))), QStringLiteral("M (C)"));

        // Stable: the same save gives the same ranges.
        ImportTable again;
        Fm27SaveImport::buildTable(save, {true}, &again);
        QCOMPARE(again.rows, table.rows);

        // Without masking: everyone with a club, all exact.
        ImportTable all;
        Fm27SaveImport::buildTable(save, {false}, &all);
        QCOMPARE(all.rows.size(), 7);
        QCOMPARE(all.rows.at(0).at(column(all, QStringLiteral("Transfer Value"))), QStringLiteral("€2.3M"));
        QCOMPARE(all.rows.at(2).at(column(all, QStringLiteral("Wage"))), QStringLiteral("€58K p/w"));
        for (const QStringList &row : all.rows) {
            for (int c = 13; c < row.size(); ++c)
                QVERIFY(!row.at(c).contains(QLatin1Char('-')));
        }
    }

    void hiddenAttributesOnlyOnOptIn()
    {
        // Off (default): no hidden column, and an import clears earlier values.
        // On: exact values for the imported players. Familiarity with every
        // position travels either way.
        QTemporaryDir dir;
        Database db(QStringLiteral("hidden_opt_in"));
        QVERIFY(db.open(dir.filePath(QStringLiteral("players.db"))));
        std::vector<Player> players(1);
        players[0].uid = QStringLiteral("20");
        players[0].name = QStringLiteral("Player");
        QVERIFY(db.upsertPlayers(players));
        SaveData save;
        save.clubName = QStringLiteral("Home FC");
        save.players = {makePlayer(20, 1, QStringLiteral("Player"), 500, save.clubName, 12)};
        save.players[0].attributes[Consistency] = 14;
        save.players[0].attributes[InjuryProneness] = 3;
        save.players[0].personality[Pressure] = 17;
        save.players[0].positions[PosAMR] = 9;

        ImportTable table;
        Fm27SaveImport::buildTable(save, {true, false}, &table);
        QCOMPARE(column(table, QStringLiteral("Consistency")), -1);
        QCOMPARE(column(table, QStringLiteral("Pressure")), -1);
        const auto refresh = [&](const ImportTable &t) -> Player {
            ImportError error;
            HtmlImporter::forceUpdateSinglePlayer(t, db, db.loadPlayers(), QStringLiteral("20"),
                                                   &error, QStringLiteral("fm27"));
            if (error.code != ImportErrorCode::None)
                qWarning("refresh failed: %s", qPrintable(error.message));
            return db.loadPlayers()[0];
        };
        const auto guard = qScopeGuard([] { Fm27SaveImport::setHiddenAttributes(false); });
        Player player = refresh(table);
        QVERIFY(!player.hasAttr(idx(Attr::Consistency)));
        QCOMPARE(int(player.positionRatings[size_t(PositionFamiliarity::indexOf(QStringLiteral("M (C)")))]), 20);
        QCOMPARE(int(player.positionRatings[size_t(PositionFamiliarity::indexOf(QStringLiteral("AM (R)")))]), 9);
        QCOMPARE(int(player.positionRatings[size_t(PositionFamiliarity::indexOf(QStringLiteral("GK")))]), 1);

        ImportTable withHidden;
        Fm27SaveImport::buildTable(save, {true, true}, &withHidden);
        QCOMPARE(withHidden.rows.at(0).at(column(withHidden, QStringLiteral("Consistency"))), QStringLiteral("14"));
        QCOMPARE(withHidden.rows.at(0).at(column(withHidden, QStringLiteral("Pressure"))), QStringLiteral("17"));
        Fm27SaveImport::setHiddenAttributes(true);
        player = refresh(withHidden);
        QCOMPARE(int(player.attrLo[idx(Attr::Consistency)]), 14);
        QCOMPARE(int(player.attrHi[idx(Attr::Consistency)]), 14);
        QCOMPARE(int(player.attrLo[idx(Attr::InjuryProneness)]), 3);
        QCOMPARE(int(player.attrLo[idx(Attr::Pressure)]), 17);

        // Switched off: the next import drops them, and so does the database.
        Fm27SaveImport::setHiddenAttributes(false);
        player = refresh(withHidden);
        QVERIFY(!player.hasAttr(idx(Attr::Consistency)));
        Fm27SaveImport::setHiddenAttributes(true);
        refresh(withHidden);
        QVERIFY(db.clearHiddenAttributes());
        QVERIFY(!db.loadPlayers()[0].hasAttr(idx(Attr::Pressure)));
    }

    // Optional: a real save, end to end through the regular importer.
    void naturalPositionsPreserveManualOverridesOnRefresh()
    {
        QTemporaryDir dir;
        Database db(QStringLiteral("natural_refresh"));
        QVERIFY(db.open(dir.filePath(QStringLiteral("players.db"))));
        std::vector<Player> players(1);
        players[0].uid = QStringLiteral("10");
        players[0].name = QStringLiteral("Player");
        players[0].naturalPositionsManual = true;
        players[0].naturalPositions = {QStringLiteral("AM (L)")};
        QVERIFY(db.upsertPlayers(players));
        SaveData save;
        save.clubName = QStringLiteral("Home FC");
        save.players = {makePlayer(20, 1, QStringLiteral("Player"), 500, save.clubName, 12)};
        ImportTable table;
        Fm27SaveImport::buildTable(save, {true}, &table);
        ImportError error;
        HtmlImporter::forceUpdateSinglePlayer(table, db, db.loadPlayers(), QStringLiteral("10"),
                                               &error, QStringLiteral("fm27"));
        QCOMPARE(error.code, ImportErrorCode::None);
        auto refreshed = db.loadPlayers();
        QCOMPARE(refreshed[0].saveNaturalPositions, QStringList{QStringLiteral("M (C)")});
        QCOMPARE(refreshed[0].effectiveNaturalPositions(), QStringList{QStringLiteral("AM (L)")});
        refreshed[0].naturalPositions.clear(); // explicit empty is also preserved
        QVERIFY(db.upsertPlayers(refreshed));
        HtmlImporter::forceUpdateSinglePlayer(table, db, db.loadPlayers(), QStringLiteral("10"),
                                               &error, QStringLiteral("fm27"));
        QCOMPARE(error.code, ImportErrorCode::None);
        QVERIFY(db.loadPlayers()[0].effectiveNaturalPositions().isEmpty());
    }

    void realSave()
    {
        const QString path = qEnvironmentVariable("FM27_TEST_SAVE");
        if (path.isEmpty())
            QSKIP("FM27_TEST_SAVE not set");
        QElapsedTimer timer;
        timer.start();
        SaveData save;
        QString error;
        QVERIFY2(readSave(path, &save, &error), qPrintable(error));
        qInfo() << "read" << save.players.size() << "players in" << timer.elapsed() << "ms, build" << save.build
                << "date" << save.gameDate << "club" << save.clubName;
        QVERIFY(save.players.size() > 50000);
        QVERIFY(!save.clubName.isEmpty());

        QTemporaryDir dir;
        Database db(QStringLiteral("fm27_save_test"));
        QVERIFY(db.open(dir.filePath(QStringLiteral("t.db"))));
        Fm27SaveImport::setAttributeMasking(true);
        timer.restart();
        const ImportResult result = HtmlImporter::importFile(path, db, {}, {}, QStringLiteral("fm27"));
        QVERIFY2(result.success, qPrintable(result.error));
        qInfo() << "imported" << result.playersImported << "players in" << timer.elapsed() << "ms; unknown columns"
                << result.unknownColumns;
        QVERIFY(result.playersImported > 20);
        QVERIFY(result.unknownColumns.isEmpty());
        const auto imported = db.loadPlayers();
        ImportTable expected;
        Fm27SaveImport::buildTable(save, {true}, &expected);
        int checked = 0;
        for (const Player &player : imported) {
            if (!expected.naturalPositionsByUid.contains(player.uid))
                continue;
            QCOMPARE(player.saveNaturalPositions, expected.naturalPositionsByUid.value(player.uid));
            QVERIFY(!player.naturalPositionsManual);
            ++checked;
        }
        QVERIFY(checked > 10);

        // Without masking every player with a club arrives (tens of thousands).
        Database all(QStringLiteral("fm27_save_test_all"));
        QVERIFY(all.open(dir.filePath(QStringLiteral("all.db"))));
        Fm27SaveImport::setAttributeMasking(false);
        timer.restart();
        const ImportResult unmasked = HtmlImporter::importFile(path, all, {}, {}, QStringLiteral("fm27"));
        Fm27SaveImport::setAttributeMasking(true);
        QVERIFY2(unmasked.success, qPrintable(unmasked.error));
        qInfo() << "imported unmasked" << unmasked.playersImported << "players in" << timer.elapsed() << "ms";
        QVERIFY(unmasked.playersImported > 10 * result.playersImported);
    }
};

QTEST_GUILESS_MAIN(TestFm27Save)
#include "test_fm27save.moc"
