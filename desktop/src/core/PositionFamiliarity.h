#pragma once

// Position familiarity: the 1-20 value the game keeps for every player and
// position (shown in the game as coloured dots, Natural to Ineffective). The
// FM27 save carries all of them; exports only list the positions of 15 and
// more. The squad builder turns a value into a factor on the player's score
// with an adjustable curve.

#include <QString>
#include <QStringList>

#include <array>
#include <cstdint>

namespace fm::PositionFamiliarity {

inline constexpr int kCount = 14;
using Ratings = std::array<uint8_t, kCount>; // 1-20 each, all 0 = unknown

// The game positions with a value, in storage order, spelt as
// parsePositionString() spells them ("GK", "D (L)", "DM", "ST (C)", ...).
const QStringList &positions();
// Index into Ratings for a game position; -1 if it has none.
int indexOf(const QString &position);

bool known(const Ratings &ratings);
// "1,20,10,..." in storage order; empty when unknown.
QString pack(const Ratings &ratings);
// Inverse of pack(); anything malformed gives an unknown (all 0) result.
Ratings unpack(const QString &text);

// Highest value among `positions` (game positions); 0 when none has one.
int best(const Ratings &ratings, const QStringList &positions);

// The curve: full value from `full` up, nothing below `lowest`, between the
// two the factor rises from `lowestFactor` towards 1 and flattens out near
// `full` (shape 1 = straight line, higher = gentler near full).
struct Curve {
    int full = 8;
    int lowest = 5;
    double lowestFactor = 0.70;
    double shape = 2.0;

    // Factor for a 1-20 value: 0 = not eligible.
    double factor(int rating) const;
    bool operator==(const Curve &) const = default;
};

} // namespace fm::PositionFamiliarity
