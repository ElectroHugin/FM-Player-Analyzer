#pragma once

// Side switches between the two line-ups of an FM27 tactic: which changes of
// flank a player may make between his slot without the ball (his base
// position) and his slot with the ball when the Best XI is picked
// automatically. Manual bridges are never restricted. Changes of height are
// always free.

#include <QString>

#include <array>

namespace fm::SideSwitch {

// Lines of the pitch, taken from the slot without the ball.
enum Line { Defense, DefensiveMidfield, Midfield, AttackingMidfield, Strikers };
inline constexpr int kLineCount = 5;

enum class Level { Strict, Balanced, Free, Custom };

struct Rules {
    // Per line of the slot without the ball: left <-> right allowed,
    // centre <-> flank allowed.
    std::array<bool, kLineCount> leftRight{};
    std::array<bool, kLineCount> centreSide{};

    // True when no change of flank is restricted (today's behaviour).
    bool unrestricted() const;
    bool operator==(const Rules &) const = default;
};

Rules preset(Level level); // Custom gives Balanced
Level levelOf(const Rules &rules);

// "strict", "balanced", "free", "custom" and back (unknown -> Balanced).
QString levelKey(Level level);
Level levelFromKey(const QString &key);

// "lr=0,0,0,1,0;cs=1,1,1,1,1"; malformed text gives Balanced.
QString pack(const Rules &rules);
Rules unpack(const QString &text);

// -1 left flank, 0 centre, +1 right flank (strikers and the goalkeeper are
// central). Unknown slots count as centre.
int sideOf(const QString &slot);
// Line of a slot; -1 for the goalkeeper or an unknown slot.
int lineOf(const QString &slot);

// May a player take `ipSlot` with the ball and `oopSlot` without it?
bool allows(const Rules &rules, const QString &ipSlot, const QString &oopSlot);

} // namespace fm::SideSwitch
