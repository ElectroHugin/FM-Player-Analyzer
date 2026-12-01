#pragma once

#include "../AppContext.h"
#include "core/Development.h"
#include "core/ImportHistory.h"
#include "core/ProfileStore.h"
#include "core/TrainingAdvice.h"
#include "core/Utils.h"

#include <QCoreApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLocale>
#include <QSet>
#include <QHeaderView>
#include <QScrollBar>
#include <QStyle>
#include <QStringList>
#include <QTableWidget>

#include <algorithm>

namespace fm {

// Hover label per development snapshot: the in-game date of its import when
// known ("15.01.27 · 06.11.26 18:40"), else the upload time alone.
inline QStringList developmentSnapshotLabels(AppContext &context,
                                             const Development::Timeline &timeline)
{
    const std::vector<ImportHistory::ImportRecord> imports = context.database().imports();
    QStringList labels;
    labels.reserve(timeline.size());
    for (const Development::Session &session : timeline.sessions) {
        const QString upload = QLocale().toString(session.last, QLocale::ShortFormat);
        const QDate gameDate = ImportHistory::gameDateAt(imports, session.last);
        labels << (gameDate.isValid()
                       ? QStringLiteral("%1 · %2")
                             .arg(QLocale().toString(gameDate, QLocale::ShortFormat), upload)
                       : upload);
    }
    return labels;
}

// In-game date per development snapshot (invalid when the import had none).
inline QList<QDate> developmentSnapshotGameDates(AppContext &context,
                                                 const Development::Timeline &timeline)
{
    const std::vector<ImportHistory::ImportRecord> imports = context.database().imports();
    QList<QDate> dates;
    dates.reserve(timeline.size());
    for (const Development::Session &session : timeline.sessions)
        dates << ImportHistory::gameDateAt(imports, session.last);
    return dates;
}

// Tactic names with the (club or national) favorite tactics first — the
// legacy ordering used by Best XI, Gap Analysis and the national pages.
inline QStringList favoritesFirstTactics(AppContext &context, bool national)
{
    const QString key1 = national ? QStringLiteral("national_fav_tactic_1")
                                  : QStringLiteral("favorite_tactic_1");
    const QString key2 = national ? QStringLiteral("national_fav_tactic_2")
                                  : QStringLiteral("favorite_tactic_2");
    const QString fav1 = context.database().setting(key1);
    const QString fav2 = context.database().setting(key2);
    QStringList tactics = context.definitions().tacticNames();
    std::sort(tactics.begin(), tactics.end());
    QStringList ordered;
    if (!fav1.isEmpty() && tactics.contains(fav1))
        ordered << fav1;
    if (!fav2.isEmpty() && tactics.contains(fav2) && fav2 != fav1)
        ordered << fav2;
    for (const QString &tactic : tactics) {
        if (!ordered.contains(tactic))
            ordered << tactic;
    }
    return ordered;
}

// Header tooltip of a role column: the full name and, for FM27, in words
// whether it is the role with or without ball.
inline QString roleHeaderToolTip(const Definitions &definitions, const QString &role)
{
    QString text = definitions.roleDisplayMap().value(role, role);
    const QString phase = definitions.rolePhase(role);
    if (phase == QLatin1String("ip"))
        text += QStringLiteral("\n")
                + QCoreApplication::translate("fm::PageHelpers", "Role in possession");
    else if (phase == QLatin1String("oop"))
        text += QStringLiteral("\n")
                + QCoreApplication::translate("fm::PageHelpers", "Role out of possession");
    return text;
}

// Setting that stores the manual bridges of a tactic: "bridges/<tactic>" for
// the starting XI, "bridges_bteam/<tactic>" for the B-team.
inline QString manualBridgesKey(const QString &tactic, bool bTeam = false)
{
    return (bTeam ? QStringLiteral("bridges_bteam/") : QStringLiteral("bridges/")) + tactic;
}

// Manual bridges of a two-phase tactic (Best XI page, right-click on a
// player of the starting XI or B-team): uid -> (slot with ball, slot without
// ball), stored per tactic (manualBridgesKey). With a pool, bridges of
// players not in it (sold, injured, not registered) are left out.
inline QHash<QString, QPair<QString, QString>>
loadManualBridges(AppContext &context, const QString &tactic,
                  const std::vector<const Player *> *pool = nullptr, bool bTeam = false)
{
    QHash<QString, QPair<QString, QString>> bridges;
    if (!context.definitions().isTwoPhaseTactic(tactic))
        return bridges;
    const QJsonObject obj =
        QJsonDocument::fromJson(
            context.database().setting(manualBridgesKey(tactic, bTeam)).toUtf8())
            .object();
    QSet<QString> inPool;
    if (pool) {
        for (const Player *player : *pool)
            inPool.insert(player->uid);
    }
    for (auto it = obj.begin(); it != obj.end(); ++it) {
        if (pool && !inPool.contains(it.key()))
            continue;
        const QJsonArray pair = it.value().toArray();
        if (pair.size() == 2)
            bridges.insert(it.key(), {pair.at(0).toString(), pair.at(1).toString()});
    }
    return bridges;
}

// Training age windows from config ([Training] section).
inline TrainingAdvice::AgeWindows trainingWindows(AppContext &context)
{
    AppConfig &c = context.config();
    TrainingAdvice::AgeWindows w;
    w.explosivePeak = c.trainingSetting(QStringLiteral("explosive_peak_age"));
    w.explosiveLocked = c.trainingSetting(QStringLiteral("explosive_locked_age"));
    w.strengthPeak = c.trainingSetting(QStringLiteral("strength_peak_age"));
    w.strengthLocked = c.trainingSetting(QStringLiteral("strength_locked_age"));
    w.technicalPeak = c.trainingSetting(QStringLiteral("technical_peak_age"));
    w.technicalLocked = c.trainingSetting(QStringLiteral("technical_locked_age"));
    return w;
}

// The save's training profile (Settings -> Training); without a stored
// profile the standard one from the age windows.
inline TrainingAdvice::TrainingProfile trainingProfile(AppContext &context)
{
    QByteArray json;
    TrainingAdvice::TrainingProfile profile;
    if (ProfileStore(context.database()).readDocument(ProfileStore::trainingProfileDocument(), json)
        && !json.isEmpty()
        && TrainingAdvice::TrainingProfile::fromJson(QJsonDocument::fromJson(json).object(), &profile))
        return profile;
    return TrainingAdvice::standardProfile(trainingWindows(context));
}

// Roles a player may train for: intersection of the roles he can play and the
// roles the given tactic actually uses, ordered naturally. "Can play" = his
// assigned roles (which the user curates on the role pages); only when he has
// none do we fall back to the roles his positions allow. Usually a handful.
inline QStringList trainingRoleChoices(AppContext &context, const Player &player,
                                       const QString &tactic)
{
    QSet<QString> playerRoles;
    if (!player.assignedRoles.isEmpty()) {
        for (const QString &role : player.assignedRoles)
            playerRoles.insert(role);
    } else {
        const auto posMap = context.definitions().positionToRoleMapping();
        for (const QString &pos : parsePositionString(player.positionRaw)) {
            for (const QString &role : posMap.value(pos))
                playerRoles.insert(role);
        }
    }
    // Both line-ups of an FM27 tactic count.
    const QStringList tacticRoles = context.definitions().tacticRoleList(tactic);
    const QSet<QString> tacticRoleSet(tacticRoles.cbegin(), tacticRoles.cend());

    QStringList result;
    for (const QString &role : playerRoles) {
        if (tacticRoleSet.contains(role))
            result << role;
    }
    return context.definitions().sortRolesNaturally(result);
}

// The role with the best current DWRS among the choices (empty if none).
inline QString bestTrainingRole(AppContext &context, const Player &player,
                                const QStringList &choices)
{
    QString best;
    double bestValue = -1.0;
    for (const QString &role : choices) {
        const double v = context.ratings().value(role).value(player.uid, 0.0);
        if (v > bestValue) {
            bestValue = v;
            best = role;
        }
    }
    return best;
}

// Effective training role: the player's saved choice if still valid, else the
// best-DWRS role among the choices.
inline QString effectiveTrainingRole(AppContext &context, const Player &player,
                                     const QStringList &choices)
{
    if (!player.trainingRole.isEmpty() && choices.contains(player.trainingRole))
        return player.trainingRole;
    return bestTrainingRole(context, player, choices);
}

// Uids of the saved national squad (ids live in the DB, uids in the store).
inline QSet<QString> nationalSquadUids(AppContext &context)
{
    QSet<QString> uids;
    for (const Player &player : context.store().players()) {
        if (player.inNationalSquad)
            uids.insert(player.uid);
    }
    return uids;
}

// Sizes a table exactly to its rows and columns: no inner scroll bars and no
// empty stretch on the right. Tables wider than the page still scroll with it.
// fixedWidth: always exactly as wide as the content (for narrow tables that
// sit side by side); otherwise at most that wide.
// maxColumnWidth > 0 caps wide columns; with word wrap on, their text wraps.
inline void fitTableToContents(QTableWidget *table, bool fixedWidth = false,
                               int maxColumnWidth = 0)
{
    table->horizontalHeader()->setStretchLastSection(false);
    table->resizeColumnsToContents();
    if (maxColumnWidth > 0) {
        for (int c = 0; c < table->columnCount(); ++c)
            if (table->columnWidth(c) > maxColumnWidth)
                table->setColumnWidth(c, maxColumnWidth);
    }
    table->resizeRowsToContents();
    int height = qMax(table->horizontalHeader()->height(),
                      table->horizontalHeader()->sizeHint().height())
                 + 2 * table->frameWidth();
    for (int r = 0; r < table->rowCount(); ++r)
        height += table->rowHeight(r);
    int width = 2 * table->frameWidth();
    for (int c = 0; c < table->columnCount(); ++c)
        if (!table->isColumnHidden(c))
            width += table->columnWidth(c);
    // Never wider than its content; narrower windows get a sideways scroll
    // bar inside the table, so reserve its height as well.
    if (fixedWidth)
        table->setFixedWidth(width);
    else
        table->setMaximumWidth(width);
    if (table->horizontalScrollBarPolicy() != Qt::ScrollBarAlwaysOff)
        height += qMax(table->horizontalScrollBar()->sizeHint().height(),
                       table->style()->pixelMetric(QStyle::PM_ScrollBarExtent));
    table->setFixedHeight(height);
}

} // namespace fm
