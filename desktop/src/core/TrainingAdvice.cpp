#include "TrainingAdvice.h"

#include "Attributes.h"
#include "DwrsEngine.h"
#include "RatingSnapshot.h"

#include <QHash>
#include <QJsonArray>
#include <QSet>

#include <algorithm>
#include <cmath>

namespace fm {

namespace TrainingAdvice {

namespace {

// Attribute -> development group. Covers every attribute that can feed a DWRS
// rating (outfield + GK); anything unlisted defaults to Technical.
const QHash<QString, Group> &groupTable()
{
    static const QHash<QString, Group> table = {
        // Explosive physical.
        {QStringLiteral("Pace"), Group::Explosive},
        {QStringLiteral("Acceleration"), Group::Explosive},
        {QStringLiteral("Agility"), Group::Explosive},
        // Strength physical.
        {QStringLiteral("Strength"), Group::Strength},
        {QStringLiteral("Stamina"), Group::Strength},
        {QStringLiteral("Jumping Reach"), Group::Strength},
        {QStringLiteral("Balance"), Group::Strength},
        {QStringLiteral("Natural Fitness"), Group::Strength},
        // Technical (outfield).
        {QStringLiteral("Finishing"), Group::Technical},
        {QStringLiteral("Dribbling"), Group::Technical},
        {QStringLiteral("Passing"), Group::Technical},
        {QStringLiteral("Long Shots"), Group::Technical},
        {QStringLiteral("Marking"), Group::Technical},
        {QStringLiteral("First Touch"), Group::Technical},
        {QStringLiteral("Tackling"), Group::Technical},
        {QStringLiteral("Technique"), Group::Technical},
        {QStringLiteral("Crossing"), Group::Technical},
        {QStringLiteral("Heading"), Group::Technical},
        {QStringLiteral("Corners"), Group::Technical},
        // Technical (GK).
        {QStringLiteral("Aerial Reach"), Group::Technical},
        {QStringLiteral("Command of Area"), Group::Technical},
        {QStringLiteral("Handling"), Group::Technical},
        {QStringLiteral("Kicking"), Group::Technical},
        {QStringLiteral("One vs One"), Group::Technical},
        {QStringLiteral("Reflexes"), Group::Technical},
        {QStringLiteral("Throwing"), Group::Technical},
        // Mental.
        {QStringLiteral("Anticipation"), Group::Mental},
        {QStringLiteral("Concentration"), Group::Mental},
        {QStringLiteral("Vision"), Group::Mental},
        {QStringLiteral("Decisions"), Group::Mental},
        {QStringLiteral("Off the Ball"), Group::Mental},
        {QStringLiteral("Teamwork"), Group::Mental},
        {QStringLiteral("Composure"), Group::Mental},
        {QStringLiteral("Positioning"), Group::Mental},
        {QStringLiteral("Flair"), Group::Mental},
        // Character (mentoring only).
        {QStringLiteral("Work Rate"), Group::Character},
        {QStringLiteral("Determination"), Group::Character},
        {QStringLiteral("Bravery"), Group::Character},
        {QStringLiteral("Aggression"), Group::Character},
        {QStringLiteral("Leadership"), Group::Character},
    };
    return table;
}

} // namespace

Group groupOf(const QString &attrName)
{
    return groupTable().value(attrName, Group::Technical);
}

QString groupName(Group group)
{
    switch (group) {
    case Group::Explosive:
        return QStringLiteral("Explosiveness");
    case Group::Strength:
        return QStringLiteral("Strength");
    case Group::Technical:
        return QStringLiteral("Technique");
    case Group::Mental:
        return QStringLiteral("Mental");
    case Group::Character:
        return QStringLiteral("Character");
    }
    return QString();
}

double devFactor(Group group, int age, const AgeWindows &windows)
{
    const auto ramp = [age](int peak, int locked) -> double {
        if (locked <= peak)
            return age <= peak ? 1.0 : 0.0;
        if (age <= peak)
            return 1.0;
        if (age >= locked)
            return 0.0;
        return static_cast<double>(locked - age) / static_cast<double>(locked - peak);
    };
    switch (group) {
    case Group::Explosive:
        return ramp(windows.explosivePeak, windows.explosiveLocked);
    case Group::Strength:
        return ramp(windows.strengthPeak, windows.strengthLocked);
    case Group::Technical:
        return ramp(windows.technicalPeak, windows.technicalLocked);
    case Group::Mental:
        return 1.0; // never stops developing
    case Group::Character:
        return 0.0; // only via mentoring
    }
    return 0.0;
}

double TrainingBand::devFactor(int age) const
{
    if (mentoringOnly)
        return 0.0;
    if (peakAge >= kLifelongAge)
        return 1.0;
    if (lockedAge <= peakAge)
        return age <= peakAge ? 1.0 : 0.0;
    if (age <= peakAge)
        return 1.0;
    if (age >= lockedAge)
        return 0.0;
    return static_cast<double>(lockedAge - age) / static_cast<double>(lockedAge - peakAge);
}

int TrainingProfile::bandOf(const QString &attrName) const
{
    for (int i = 0; i < bands.size(); ++i)
        if (bands.at(i).attributes.contains(attrName))
            return i;
    return -1;
}

QJsonObject TrainingProfile::toJson() const
{
    QJsonArray list;
    for (const TrainingBand &band : bands) {
        QJsonObject o;
        o.insert(QStringLiteral("name"), band.name);
        o.insert(QStringLiteral("peak_age"), band.peakAge);
        o.insert(QStringLiteral("locked_age"), band.lockedAge);
        o.insert(QStringLiteral("weight"), band.weight);
        if (band.mentoringOnly)
            o.insert(QStringLiteral("mentoring_only"), true);
        o.insert(QStringLiteral("attributes"), QJsonArray::fromStringList(band.attributes));
        list.append(o);
    }
    QJsonObject root;
    root.insert(QStringLiteral("format"), QStringLiteral("fmpa-training-profile"));
    root.insert(QStringLiteral("version"), 1);
    root.insert(QStringLiteral("bands"), list);
    return root;
}

bool TrainingProfile::fromJson(const QJsonObject &json, TrainingProfile *out, QString *error)
{
    const auto fail = [error](const QString &message) {
        if (error)
            *error = message;
        return false;
    };
    if (json.value(QStringLiteral("format")).toString() != QLatin1String("fmpa-training-profile"))
        return fail(QStringLiteral("not a training profile"));
    const QJsonValue bandsValue = json.value(QStringLiteral("bands"));
    if (!bandsValue.isArray() || bandsValue.toArray().isEmpty())
        return fail(QStringLiteral("no bands"));
    QSet<QString> known; // hidden attributes cannot be trained
    for (int index = 0; index < kFirstHiddenAttr; ++index)
        known.insert(attrNames()[size_t(index)]);
    QSet<QString> used;
    TrainingProfile profile;
    for (const QJsonValue &value : bandsValue.toArray()) {
        const QJsonObject o = value.toObject();
        TrainingBand band;
        band.name = o.value(QStringLiteral("name")).toString().trimmed();
        if (band.name.isEmpty())
            return fail(QStringLiteral("band without a name"));
        band.peakAge = std::clamp(o.value(QStringLiteral("peak_age")).toInt(21), 14, kLifelongAge);
        band.lockedAge = std::clamp(o.value(QStringLiteral("locked_age")).toInt(band.peakAge), band.peakAge,
                                    kLifelongAge);
        band.weight = std::clamp(o.value(QStringLiteral("weight")).toDouble(1.0), 0.0, 5.0);
        band.mentoringOnly = o.value(QStringLiteral("mentoring_only")).toBool(false);
        for (const QJsonValue &attr : o.value(QStringLiteral("attributes")).toArray()) {
            const QString name = attr.toString();
            if (known.contains(name) && !used.contains(name)) {
                band.attributes << name;
                used.insert(name);
            }
        }
        profile.bands.append(band);
    }
    *out = profile;
    return true;
}

TrainingProfile standardProfile(const AgeWindows &windows)
{
    TrainingBand explosive{QStringLiteral("Explosive"), windows.explosivePeak, windows.explosiveLocked};
    TrainingBand strength{QStringLiteral("Strength"), windows.strengthPeak, windows.strengthLocked};
    TrainingBand technical{QStringLiteral("Technical"), windows.technicalPeak, windows.technicalLocked};
    TrainingBand mental{QStringLiteral("Mental"), kLifelongAge, kLifelongAge};
    TrainingBand character{QStringLiteral("Character"), kLifelongAge, kLifelongAge};
    character.mentoringOnly = true;
    for (int index = 0; index < kFirstHiddenAttr; ++index) { // hidden ones are not trained
        const QString &name = attrNames()[size_t(index)];
        switch (groupOf(name)) {
        case Group::Explosive: explosive.attributes << name; break;
        case Group::Strength: strength.attributes << name; break;
        case Group::Technical: technical.attributes << name; break;
        case Group::Mental: mental.attributes << name; break;
        case Group::Character: character.attributes << name; break;
        }
    }
    TrainingProfile profile;
    profile.bands = {explosive, strength, technical, mental, character};
    return profile;
}

static Advice adviceFromGains(const Player &player, const QHash<int, double> &perPoint,
                               const TrainingProfile &profile, bool legacyHeadroom)
{
    Advice advice;
    if (perPoint.isEmpty())
        return advice; // role has no ratable attributes (unknown role)
    advice.valid = true;

    constexpr double kAttrCap = 20.0;
    for (auto it = perPoint.constBegin(); it != perPoint.constEnd(); ++it) {
        const int attrIdx = it.key();
        const double value = player.attrMean(attrIdx);
        if (value <= 0.0)
            continue; // unscouted / missing — cannot advise

        const QString name = attrNames()[attrIdx];
        const int bandIndex = profile.bandOf(name);
        if (bandIndex < 0)
            continue; // in no band: not advised
        const TrainingBand &band = profile.bands.at(bandIndex);
        const Group group = groupOf(name);
        const double dev = band.devFactor(player.age);
        const double headroom = std::max(0.0, kAttrCap - value);

        Recommendation rec;
        rec.attrIndex = attrIdx;
        rec.attrName = name;
        rec.group = group;
        rec.band = band.name;
        rec.lifelong = band.lifelong();
        rec.currentValue = static_cast<int>(std::lround(value));
        rec.dwrsPerPoint = it.value();
        rec.devFactor = dev;
        rec.mentoringOnly = band.mentoringOnly;
        rec.priority = it.value() * dev * band.weight * (legacyHeadroom ? headroom : 1.0);

        if (rec.mentoringOnly) {
            // Character attrs never train via focus, but a weak one that matters
            // for the role is worth flagging for mentoring.
            if (headroom > 0.0 && it.value() > 0.0)
                advice.mentoring.push_back(rec);
        } else if (rec.priority > 0.0) {
            advice.focus.push_back(rec);
        }
    }

    const auto byPriority = [](const Recommendation &a, const Recommendation &b) {
        if (a.priority != b.priority)
            return a.priority > b.priority;
        if (a.dwrsPerPoint != b.dwrsPerPoint)
            return a.dwrsPerPoint > b.dwrsPerPoint;
        return a.currentValue < b.currentValue; // weaker first on a tie
    };
    std::sort(advice.focus.begin(), advice.focus.end(), byPriority);
    std::sort(advice.mentoring.begin(), advice.mentoring.end(),
              [](const Recommendation &a, const Recommendation &b) {
                  return a.dwrsPerPoint > b.dwrsPerPoint;
              });

    advice.formLimited = player.averageRating > 0.0 && player.averageRating < 7.0;
    return advice;
}

Advice adviseForRole(const Player &player, const QString &role, const DwrsEngine &engine,
                     const TrainingProfile &profile)
{
    return adviceFromGains(player, engine.attributeDwrsPerPoint(role), profile, true);
}

Advice adviseForRole(const Player &player, const QString &role, const RatingSnapshot &snapshot,
                     const TrainingProfile &profile)
{
    return adviceFromGains(player, snapshot.trainingGains(player, role), profile, false);
}

Advice adviseForRole(const Player &player, const QString &role, const DwrsEngine &engine,
                     const AgeWindows &windows)
{
    return adviseForRole(player, role, engine, standardProfile(windows));
}

Advice adviseForRole(const Player &player, const QString &role, const RatingSnapshot &snapshot,
                     const AgeWindows &windows)
{
    return adviseForRole(player, role, snapshot, standardProfile(windows));
}

const std::vector<TrainingFocus> &trainingFocuses()
{
    // Attribute names normalized to the app's attribute set; names that do not
    // exist here (e.g. "Free Kick Taking") simply never match
    // and contribute nothing — which is fine, they barely feed the DWRS anyway.
    static const std::vector<TrainingFocus> focuses = {
        // --- Injury Rehab (never recommended) ---
        {QStringLiteral("Quickness"), QStringLiteral("Injury Rehab"),
         {QStringLiteral("Pace"), QStringLiteral("Acceleration")}, true},
        {QStringLiteral("Agility and Balance"), QStringLiteral("Injury Rehab"),
         {QStringLiteral("Agility"), QStringLiteral("Balance")}, true},
        {QStringLiteral("Strength"), QStringLiteral("Injury Rehab"),
         {QStringLiteral("Strength"), QStringLiteral("Jumping Reach")}, true},
        {QStringLiteral("Endurance"), QStringLiteral("Injury Rehab"),
         {QStringLiteral("Stamina")}, true},
        {QStringLiteral("General Rehab"), QStringLiteral("Injury Rehab"),
         {QStringLiteral("Acceleration"), QStringLiteral("Agility"), QStringLiteral("Balance"),
          QStringLiteral("Jumping Reach"), QStringLiteral("Pace"), QStringLiteral("Strength"),
          QStringLiteral("Stamina")},
         true},
        // --- Set Pieces ---
        {QStringLiteral("Free Kick Taking"), QStringLiteral("Set Pieces"),
         {QStringLiteral("Free Kick Taking"), QStringLiteral("Technique")}, false},
        {QStringLiteral("Corner Taking"), QStringLiteral("Set Pieces"),
         {QStringLiteral("Corner Taking"), QStringLiteral("Technique")}, false},
        {QStringLiteral("Penalty Taking"), QStringLiteral("Set Pieces"),
         {QStringLiteral("Penalty Taking"), QStringLiteral("Technique")}, false},
        {QStringLiteral("Long Throws"), QStringLiteral("Set Pieces"),
         {QStringLiteral("Long Throws")}, false},
        // --- Attributes (main category for recommendations) ---
        {QStringLiteral("Quickness"), QStringLiteral("Attributes"),
         {QStringLiteral("Pace"), QStringLiteral("Acceleration")}, false},
        {QStringLiteral("Agility and Balance"), QStringLiteral("Attributes"),
         {QStringLiteral("Agility"), QStringLiteral("Balance")}, false},
        {QStringLiteral("Strength"), QStringLiteral("Attributes"),
         {QStringLiteral("Strength"), QStringLiteral("Jumping Reach")}, false},
        {QStringLiteral("Endurance"), QStringLiteral("Attributes"),
         {QStringLiteral("Stamina"), QStringLiteral("Work Rate")}, false},
        {QStringLiteral("Defensive Positioning"), QStringLiteral("Attributes"),
         {QStringLiteral("Marking"), QStringLiteral("Positioning"), QStringLiteral("Decisions")},
         false},
        {QStringLiteral("Attacking Movement"), QStringLiteral("Attributes"),
         {QStringLiteral("Off the Ball"), QStringLiteral("Anticipation"),
          QStringLiteral("Decisions")},
         false},
        {QStringLiteral("Final Third"), QStringLiteral("Attributes"),
         {QStringLiteral("Composure"), QStringLiteral("Decisions")}, false},
        {QStringLiteral("Shooting"), QStringLiteral("Attributes"),
         {QStringLiteral("Finishing"), QStringLiteral("Long Shots"), QStringLiteral("Technique")},
         false},
        {QStringLiteral("Passing"), QStringLiteral("Attributes"),
         {QStringLiteral("Vision"), QStringLiteral("Passing"), QStringLiteral("Technique")}, false},
        {QStringLiteral("Crossing"), QStringLiteral("Attributes"),
         {QStringLiteral("Crossing"), QStringLiteral("Technique")}, false},
        {QStringLiteral("Ball Control"), QStringLiteral("Attributes"),
         {QStringLiteral("First Touch"), QStringLiteral("Dribbling"), QStringLiteral("Technique")},
         false},
        {QStringLiteral("Aerial"), QStringLiteral("Attributes"),
         {QStringLiteral("Heading"), QStringLiteral("Bravery")}, false},
        {QStringLiteral("GK Reactions"), QStringLiteral("Attributes"),
         {QStringLiteral("Reflexes"), QStringLiteral("Anticipation"),
          QStringLiteral("Concentration")},
         false},
        {QStringLiteral("GK Tactical"), QStringLiteral("Attributes"),
         {QStringLiteral("Positioning"), QStringLiteral("Communication"),
          QStringLiteral("Decisions")},
         false},
        {QStringLiteral("GK Technique"), QStringLiteral("Attributes"),
         {QStringLiteral("Handling"), QStringLiteral("Composure"), QStringLiteral("Technique")},
         false},
        {QStringLiteral("GK Sweeping"), QStringLiteral("Attributes"),
         {QStringLiteral("One vs One"), QStringLiteral("Command of Area"),
          QStringLiteral("Rushing Out (Tendency)")},
         false},
        {QStringLiteral("GK Distribution (Long)"), QStringLiteral("Attributes"),
         {QStringLiteral("Kicking"), QStringLiteral("Throwing")}, false},
        {QStringLiteral("GK Distribution (Short)"), QStringLiteral("Attributes"),
         {QStringLiteral("First Touch"), QStringLiteral("Passing"), QStringLiteral("Vision")},
         false},
    };
    return focuses;
}

static FocusAdvice focusesFromAdvice(const Advice &attrAdvice, bool isGkRole)
{
    FocusAdvice out;
    // Reuse the per-attribute optimization: each trainable, role-relevant
    // attribute already carries its DWRS-gain priority. A focus is then just the
    // sum of the priorities of the attributes it trains.
    if (!attrAdvice.valid)
        return out;
    out.valid = true;
    out.formLimited = attrAdvice.formLimited;

    QHash<QString, const Recommendation *> byName;
    for (const Recommendation &r : attrAdvice.focus)
        byName.insert(r.attrName, &r);

    for (const TrainingFocus &f : trainingFocuses()) {
        if (f.rehab)
            continue; // rehab focuses are never proposed
        const bool gkFocus = f.name.startsWith(QStringLiteral("GK"));
        if (gkFocus != isGkRole)
            continue; // GK methods only for GK roles, outfield methods only otherwise

        double sum = 0.0;
        std::vector<QPair<double, QString>> contribs;
        bool allMental = true;
        bool anyLimited = false;
        for (const QString &attr : f.attributes) {
            const auto it = byName.constFind(attr);
            if (it == byName.constEnd())
                continue; // not trainable / not in this role's DWRS / character
            const Recommendation *r = it.value();
            sum += r->priority;
            contribs.push_back({r->priority, attr});
            if (!r->lifelong)
                allMental = false;
            if (!r->lifelong && r->devFactor < 0.999)
                anyLimited = true;
        }
        if (sum <= 0.0)
            continue;

        std::sort(contribs.begin(), contribs.end(),
                  [](const QPair<double, QString> &a, const QPair<double, QString> &b) {
                      return a.first > b.first;
                  });
        FocusRecommendation fr;
        fr.focus = f.name;
        fr.category = f.category;
        fr.priority = sum;
        fr.allMental = allMental;
        fr.anyLimited = anyLimited;
        for (const auto &c : contribs)
            fr.attributes << c.second;
        out.focus.push_back(fr);
    }

    std::sort(out.focus.begin(), out.focus.end(),
              [](const FocusRecommendation &a, const FocusRecommendation &b) {
                  if (a.priority != b.priority)
                      return a.priority > b.priority;
                  return a.focus < b.focus;
              });
    return out;
}

FocusAdvice adviseFocusesForRole(const Player &player, const QString &role,
                                 const DwrsEngine &engine, const AgeWindows &windows)
{
    return adviseFocusesForRole(player, role, engine, standardProfile(windows));
}

FocusAdvice adviseFocusesForRole(const Player &player, const QString &role,
                                 const RatingSnapshot &snapshot, const AgeWindows &windows)
{
    return adviseFocusesForRole(player, role, snapshot, standardProfile(windows));
}

FocusAdvice adviseFocusesForRole(const Player &player, const QString &role,
                                 const DwrsEngine &engine, const TrainingProfile &windows)
{
    // Detect a goalkeeper role from its rating attributes: GK roles rate the
    // GK-only attributes, outfield roles never do. GK training methods (name
    // starts with "GK") apply only to GK roles and vice versa — without this,
    // GK methods leak onto outfielders through shared mental attributes
    // (e.g. GK Reactions -> Anticipation/Concentration).
    static const QSet<QString> kGkMarkers = {
        QStringLiteral("Aerial Reach"), QStringLiteral("Reflexes"),
        QStringLiteral("Command of Area"), QStringLiteral("Handling"),
        QStringLiteral("One vs One")};
    bool isGkRole = false;
    {
        const QHash<int, double> perPoint = engine.attributeDwrsPerPoint(role);
        for (auto it = perPoint.constBegin(); it != perPoint.constEnd() && !isGkRole; ++it) {
            if (kGkMarkers.contains(attrNames()[it.key()]))
                isGkRole = true;
        }
    }

    return focusesFromAdvice(adviseForRole(player, role, engine, windows), isGkRole);
}

FocusAdvice adviseFocusesForRole(const Player &player, const QString &role,
                                 const RatingSnapshot &snapshot, const TrainingProfile &profile)
{
    return focusesFromAdvice(adviseForRole(player, role, snapshot, profile), snapshot.isGoalkeeperRole(role));
}

} // namespace TrainingAdvice

} // namespace fm
