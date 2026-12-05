#include "SideSwitch.h"

#include "PitchGeometry.h"

#include <QStringList>

namespace fm::SideSwitch {

namespace {

const PitchSlot *slotOf(const QString &key)
{
    return pitchGeometry(QString()).slot(key);
}

const PitchRow *rowOf(const QString &key)
{
    const PitchGeometry &geometry = pitchGeometry(QString());
    const auto it = geometry.slotPositions.constFind(key);
    return it == geometry.slotPositions.cend() ? nullptr : geometry.row(it->stratum);
}

bool parseFlags(const QString &text, std::array<bool, kLineCount> *out)
{
    const QStringList parts = text.split(QLatin1Char(','));
    if (parts.size() != kLineCount)
        return false;
    for (int i = 0; i < kLineCount; ++i) {
        if (parts[i] == QLatin1String("1"))
            (*out)[size_t(i)] = true;
        else if (parts[i] == QLatin1String("0"))
            (*out)[size_t(i)] = false;
        else
            return false;
    }
    return true;
}

QString joinFlags(const std::array<bool, kLineCount> &flags)
{
    QStringList parts;
    for (bool flag : flags)
        parts << (flag ? QStringLiteral("1") : QStringLiteral("0"));
    return parts.join(QLatin1Char(','));
}

} // namespace

bool Rules::unrestricted() const
{
    for (int i = 0; i < kLineCount; ++i) {
        if (!leftRight[size_t(i)] || !centreSide[size_t(i)])
            return false;
    }
    return true;
}

Rules preset(Level level)
{
    Rules rules;
    switch (level) {
    case Level::Free:
        rules.leftRight.fill(true);
        rules.centreSide.fill(true);
        break;
    case Level::Strict:
        rules.leftRight.fill(false);
        rules.centreSide.fill(true);
        rules.centreSide[Defense] = false;
        rules.centreSide[DefensiveMidfield] = false;
        break;
    case Level::Balanced:
    case Level::Custom:
        rules.leftRight.fill(false);
        rules.leftRight[AttackingMidfield] = true; // wingers may swap flanks
        rules.centreSide.fill(true);
        break;
    }
    return rules;
}

Level levelOf(const Rules &rules)
{
    for (Level level : {Level::Strict, Level::Balanced, Level::Free}) {
        if (preset(level) == rules)
            return level;
    }
    return Level::Custom;
}

QString levelKey(Level level)
{
    switch (level) {
    case Level::Strict:
        return QStringLiteral("strict");
    case Level::Free:
        return QStringLiteral("free");
    case Level::Custom:
        return QStringLiteral("custom");
    case Level::Balanced:
        break;
    }
    return QStringLiteral("balanced");
}

Level levelFromKey(const QString &key)
{
    if (key == QLatin1String("strict"))
        return Level::Strict;
    if (key == QLatin1String("free"))
        return Level::Free;
    if (key == QLatin1String("custom"))
        return Level::Custom;
    return Level::Balanced;
}

QString pack(const Rules &rules)
{
    return QStringLiteral("lr=%1;cs=%2").arg(joinFlags(rules.leftRight), joinFlags(rules.centreSide));
}

Rules unpack(const QString &text)
{
    Rules rules;
    bool lr = false, cs = false;
    for (const QString &part : text.split(QLatin1Char(';'))) {
        if (part.startsWith(QLatin1String("lr=")))
            lr = parseFlags(part.mid(3), &rules.leftRight);
        else if (part.startsWith(QLatin1String("cs=")))
            cs = parseFlags(part.mid(3), &rules.centreSide);
    }
    return lr && cs ? rules : preset(Level::Balanced);
}

int sideOf(const QString &slot)
{
    const PitchSlot *s = slotOf(slot);
    const PitchRow *row = rowOf(slot);
    if (!s || !row || row->order >= 5) // goalkeeper, strikers
        return 0;
    if (s->column == 0)
        return -1;
    if (s->column == 4)
        return 1;
    return 0;
}

int lineOf(const QString &slot)
{
    const PitchRow *row = rowOf(slot);
    if (!row || row->order < 1 || row->order > kLineCount)
        return -1;
    return row->order - 1;
}

bool allows(const Rules &rules, const QString &ipSlot, const QString &oopSlot)
{
    const int line = lineOf(oopSlot);
    if (line < 0)
        return true; // goalkeeper: handled elsewhere
    const int a = sideOf(ipSlot);
    const int b = sideOf(oopSlot);
    if (a == b)
        return true;
    if (a != 0 && b != 0)
        return rules.leftRight[size_t(line)];
    return rules.centreSide[size_t(line)];
}

} // namespace fm::SideSwitch
