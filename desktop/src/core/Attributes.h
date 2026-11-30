#pragma once

#include <QHash>
#include <QString>
#include <array>
#include <cstdint>

namespace fm {

// The visible 1-20 attributes, in a fixed canonical order. Index into
// Player::attrLo/attrHi. Names are the full names used as DB columns in the
// legacy app (attribute_mapping values), which keeps the migration and the
// DWRS spec readable.
enum class Attr : uint8_t {
    OneVsOne,
    Acceleration,
    AerialReach,
    Aggression,
    Agility,
    Anticipation,
    Balance,
    Bravery,
    CommandOfArea,
    Concentration,
    Composure,
    Corners,
    Crossing,
    Decisions,
    Determination,
    Dribbling,
    Finishing,
    FirstTouch,
    Flair,
    Handling,
    Heading,
    JumpingReach,
    Kicking,
    Leadership,
    LongShots,
    Marking,
    OffTheBall,
    Pace,
    Passing,
    Positioning,
    Reflexes,
    RushingOutTendency,
    Stamina,
    Strength,
    Tackling,
    Teamwork,
    Technique,
    Throwing,
    Vision,
    WorkRate,
    // Added for FM27 goalkeeper roles (schema v10); FM24 never imports or rates
    // them (FmDataVersion::unratedAttributes).
    Communication,
    Eccentricity,
    // Appended in schema v17: never reorder persisted attribute indexes.
    NaturalFitness,
    FreeKickTaking,
    LongThrows,
    PenaltyTaking,
    Punching,
    // Hidden in the game; read from the FM27 save only when the user opts in
    // (schema v20). Never trained, never weighted by default.
    Consistency,
    ImportantMatches,
    Pressure,
    Professionalism,
    Temperament,
    InjuryProneness,
    Dirtiness,
    Versatility,
    Count // = 55
};

inline constexpr int kAttrCount = static_cast<int>(Attr::Count);
// The visible attributes come first; from here on they are hidden ones.
inline constexpr int kFirstHiddenAttr = static_cast<int>(Attr::Consistency);
inline constexpr bool isHiddenAttribute(int attrIndex)
{
    return attrIndex >= kFirstHiddenAttr && attrIndex < kAttrCount;
}

// Full display/DB name for each attribute, indexed by Attr.
const std::array<QString, kAttrCount> &attrNames();

// Full name ("Acceleration") -> Attr index; -1 if not a rated attribute.
int attrIndexByName(const QString &fullName);

inline int idx(Attr a) { return static_cast<int>(a); }

} // namespace fm
