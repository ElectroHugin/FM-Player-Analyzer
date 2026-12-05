#pragma once

#include "Player.h"
#include "SideSwitch.h"

#include <QHash>
#include <QSet>
#include <QString>
#include <QStringList>

#include <memory>
#include <vector>

namespace fm {

class AppConfig;
class Definitions;
class RatingSnapshot;

// Normalized DWRS per role per player uid (numeric 0-100), the C++ mirror of
// legacy master_role_ratings.
using RoleRatings = QHash<QString, QHash<QString, double>>;

// One slot of a computed XI.
// A cap on how many players of a group may start (e.g. at most 5 non-EU
// players in the Swiss Super League's starting XI). Inactive by default.
struct XiLimit {
    QSet<QString> uids; // the limited group
    int max = -1;       // at most this many of them in the starting XI
    bool active() const { return max >= 0 && !uids.isEmpty(); }
};

struct XiCell {
    QString playerUid; // empty = slot unfilled
    QString name = QStringLiteral("-");
    double rating = 0.0; // whole percent (legacy truncates to int for display)
    QString apt;
    // FM27 two-phase line-ups: the player plays this slot as a stand-in at a
    // lower value (familiarity below the curve's full value, or without
    // familiarity values a position he does not have).
    bool offPosition = false;
    // Factor on his value here: familiarity curve (save data) or the
    // off-position factor (exports); 1 = full.
    double positionFactor = 1.0;
    bool isFilled() const { return !playerUid.isEmpty(); }
};

struct DepthOption {
    QString playerUid;
    QString name;
    double rating = 0.0;
    QString apt;
    int age = 0;
};

// Result of calculate_squad_and_surplus.
struct SquadResult {
    QHash<QString, XiCell> startingXi; // slot -> cell (every tactic slot present)
    QHash<QString, XiCell> bTeam;
    QHash<QString, QList<DepthOption>> bestDepthOptions; // role -> best option(s)
    std::vector<const Player *> depthPool; // remaining after XI + B-team, in pool order
    QSet<QString> depthPlayerUids;
    QSet<QString> coreSquadUids; // XI + B-team + depth
    // Two-phase tactic (calculateSquadForTactic): the slots are those of the
    // line-up without ball and a cell's rating is the player's value over
    // both line-ups (valueOfUid, untruncated).
    bool twoPhase = false;
    QHash<QString, double> valueOfUid;
    QHash<QString, QPair<QString, QString>> slotsOfUid; // uid -> (ip slot, oop slot)
};

// Best XI and B-team of a two-phase tactic (FM26+): every player of a team has
// one slot in the in-possession line-up and one in the out-of-possession
// line-up; which slot goes with which is the result of the optimisation, not
// part of the tactic.
struct TwoPhaseSquadResult {
    QHash<QString, XiCell> startingIp;  // ip slot -> cell (rating = ip role DWRS)
    QHash<QString, XiCell> startingOop; // oop slot -> cell (rating = oop role DWRS)
    QHash<QString, XiCell> bTeamIp;
    QHash<QString, XiCell> bTeamOop;
    QHash<QString, QPair<QString, QString>> slotsOfUid; // uid -> (ip slot, oop slot)
    QHash<QString, double> valueOfUid;                  // uid -> a*ip + (1-a)*oop DWRS
    double startingBridgeLoss = 0.0; // unrounded DWRS below the initial assignment
    double bTeamBridgeLoss = 0.0;
    std::vector<const Player *> depthPool; // not in XI or B-team, pool order
};

// One way to move a starting-XI player to another slot of one line-up
// (SquadBuilder::bridgeOptions).
struct BridgeOption {
    QString slot;    // the new slot
    QString swapUid; // who held it and takes the player's old slot ("" = empty)
    QHash<QString, QPair<QString, QString>> bridges; // fixed bridges to apply
    double total = 0.0; // value of the player's team with it (startingValue or bTeamValue)
    bool bTeam = false; // bridges belong to the B-team (else the starting XI)
};

// A starting-XI player who changes his place in a replacement plan.
// Slots are (with ball, without ball); a one-line-up tactic repeats the slot.
struct PlaceMove {
    QString uid;
    QPair<QString, QString> from;
    QPair<QString, QString> to;
};

// How the starting XI copes when one of its players is missing: exactly one
// extra player comes in, the others may change places
// (SquadBuilder::replacementPlans).
struct ReplacementPlan {
    QString inUid;                   // the extra player ("" = nobody fits)
    QPair<QString, QString> inSlots; // where he plays (ip, oop)
    QList<PlaceMove> moves;          // other starters who change place
    double inValue = 0.0;            // his value over both line-ups (DWRS)
    double total = 0.0;              // starting-XI value with the plan
    bool complete = false;           // every place the XI had is filled again
    // Who now holds the missing player's own places (ip, oop): the extra
    // player or a starter who moved there ("" = the place stays empty).
    QString coverIp;
    QString coverOop;
};

// Plans for the absence of one starting-XI player, best first.
struct OutageCover {
    QString outUid;
    QPair<QString, QString> outSlots; // his places (ip, oop)
    double outValue = 0.0;            // his value over both line-ups (DWRS)
    double current = 0.0;             // starting-XI value with him
    QList<ReplacementPlan> plans;     // empty plans[0].inUid = no one fits
};

// Result of calculate_development_squads.
struct DevelopmentSquads {
    QHash<QString, XiCell> youthXi;
    QHash<QString, XiCell> secondTeamXi;
    std::vector<const Player *> loanCandidates; // most promising first
    std::vector<const Player *> sellCandidates; // sorted by last name
};

// Grew out of legacy squad_logic.py. The starting XI and B-team are no longer
// picked greedily ("weakest link first") but jointly and provably optimally as
// an assignment problem (see calculateSquadAndSurplus). Pools are ordered lists
// of players (legacy list order = DB row order); the remaining tie-breaking
// replicates Python's stable sorts and the tactic slot order from
// Definitions::tacticSlotOrder.
class SquadBuilder
{
public:
    SquadBuilder(const Definitions &definitions, const AppConfig &config);

    const Definitions &definitions() const { return m_definitions; }

    // Rebuild cached config values after settings change.
    void reloadConfig();

    // Rates roles a player has not been assigned (FM27 stand-ins on a slot
    // outside his positions). Without a snapshot such slots stay closed.
    void setRatingSnapshot(std::shared_ptr<const RatingSnapshot> snapshot)
    {
        m_ratingSnapshot = std::move(snapshot);
    }

    // Starting XI and B-team for a tactic, chosen together so that — strictly
    // in this order — the most XI slots are filled, the XI total score is
    // maximal, then the most B-team slots are filled and the B-team total is
    // maximal (score = DWRS x playing-time weight x natural-position bonus).
    // Exact, not heuristic. Plus depth options and the remaining pool.
    SquadResult calculateSquadAndSurplus(const std::vector<const Player *> &pool,
                                         const QHash<QString, QString> &positions,
                                         const QStringList &slotOrder,
                                         const RoleRatings &ratings,
                                         bool applyAptWeight = true,
                                         const XiLimit &xiLimit = {}) const;

    // Two-phase tactic (FM26+, see algorithmus-zwei-aufstellungen.md): picks
    // the 11 players and, for each, one in-possession and one out-of-possession
    // slot so that — strictly in this order — the most players are placed and
    // the summed value is maximal; value = ipShare * score(ip role) +
    // (1 - ipShare) * score(oop role), score = DWRS x playing-time weight x
    // natural-position bonus x position factor. The position factor comes
    // from the player's familiarity with the slot's positions
    // (AppConfig::familiarityCurve) when the save supplied it; below the
    // curve's lowest value the slot is closed. Without familiarity values a
    // slot outside the player's positions is a stand-in with the off-position
    // factor (AppConfig::offPositionFactor). The rating comes from the
    // rating snapshot when the role is not assigned. Goalkeeper slots stay
    // strict both ways. Exact (minimum-cost flow). The B-team is then chosen the same way from
    // the remaining players. For each selected team, refine its assignment
    // within bridgeTolerance (raw and weighted totals): manual central sides
    // first, then minimum total distance between phases. The roster is fixed.
    // fixedBridges: manual bridges uid -> (ip slot, oop slot) for the
    // starting XI; an empty slot leaves that phase free. A fixed player may
    // only take his slot, nobody else may take it; the rest is optimised.
    // bTeamBridges: the same for the B-team; only players who are left after
    // the starting XI count, the others are ignored.
    // xiLimit caps a group in the starting XI (Lagrangian penalty on the
    // group, the smallest one that keeps the cap; exact whenever the cap is
    // reached exactly or not binding). The B-team is not limited.
    using Bridges = QHash<QString, QPair<QString, QString>>;
    TwoPhaseSquadResult calculateTwoPhaseSquad(const std::vector<const Player *> &pool,
                                               const QString &tactic, const RoleRatings &ratings,
                                               double ipShare, bool applyAptWeight = true,
                                               const Bridges &fixedBridges = {},
                                               const XiLimit &xiLimit = {},
                                               const Bridges &bTeamBridges = {}) const;

    // Sum of the starting XI's values over both line-ups.
    static double startingValue(const TwoPhaseSquadResult &squad);
    // The same for the B-team.
    static double bTeamValue(const TwoPhaseSquadResult &squad);

    // The other slots `uid` could take in one line-up (ipPhase) on top of the
    // fixed bridges: the holder of a slot swaps to his old one. Works for a
    // player of the starting XI (options carry `fixed` plus the move) and of
    // the B-team (options carry `bTeamFixed` plus the move, bTeam = true).
    // Each option carries the bridges to store and the resulting value of
    // the player's team.
    QList<BridgeOption> bridgeOptions(const std::vector<const Player *> &pool,
                                      const QString &tactic, const RoleRatings &ratings,
                                      double ipShare, const Bridges &fixed, const QString &uid,
                                      bool ipPhase, bool applyAptWeight = true,
                                      const XiLimit &xiLimit = {},
                                      const Bridges &bTeamFixed = {}) const;

    // Best XI, B-team and depth for a tactic by name: calculateSquadAndSurplus
    // for a one-line-up tactic, calculateTwoPhaseSquad (with the configured
    // share "with ball") folded into a SquadResult for a two-phase tactic,
    // with the user's manual bridges (fixedBridges) if given.
    SquadResult calculateSquadForTactic(const std::vector<const Player *> &pool,
                                        const QString &tactic, const RoleRatings &ratings,
                                        bool applyAptWeight = true,
                                        const Bridges &fixedBridges = {},
                                        const XiLimit &xiLimit = {}) const;

    // Squad depth per starting-XI player: if he is missing, which ONE extra
    // player of the pool restores the XI best, and who of the other starters
    // changes place for it (they may be redistributed; the manual bridges of
    // the others stay). A plan is complete when the extra player and every
    // remaining starter get a place again; complete plans come first, then
    // the higher starting-XI value, then the fewer starters who change place
    // (stable otherwise). At most maxPlans plans per player.
    // xiLimit: the same cap as the displayed starting XI, so the plans start
    // from exactly that XI and keep the cap.
    // Works for both kinds of tactic (one line-up: ip == oop slot).
    QList<OutageCover> replacementPlans(const std::vector<const Player *> &pool,
                                        const QString &tactic, const RoleRatings &ratings,
                                        bool applyAptWeight = true,
                                        const Bridges &fixedBridges = {},
                                        const XiLimit &xiLimit = {},
                                        int maxPlans = 3) const;

    DevelopmentSquads calculateDevelopmentSquads(
        const std::vector<const Player *> &secondTeamPlayers,
        const std::vector<const Player *> &firstTeamRemnants,
        const QHash<QString, QString> &positions, const QStringList &slotOrder,
        const RoleRatings &ratings, const QSet<QString> &depthPlayerUids) const;

    // Highest rating across the player's assigned roles (legacy
    // best_dwrs_for_player).
    static double bestDwrsForPlayer(const Player &player, const RoleRatings &ratings);

private:
    // Best depth option per role among players outside XI and B-team.
    void fillDepthOptions(const std::vector<const Player *> &pool,
                          const QSet<QString> &xiOrBTeamUids, const QStringList &roles,
                          const RoleRatings &ratings, SquadResult &result) const;

    const Definitions &m_definitions;
    const AppConfig &m_config;

    int m_maxDepthRoles = 2;
    int m_minLoanTalent = 45;
    int m_minLoanAge = 17;
    int m_youthLoanOverAge = 18;
    int m_outfielderCap = 20;
    int m_goalkeeperCap = 25;
    double m_naturalPosMultiplier = 1.0;
    double m_offPositionFactor = 0.0;
    PositionFamiliarity::Curve m_familiarity;
    SideSwitch::Rules m_sideRules;
    double m_familiarityTieTolerance = 0.0;
    QHash<QString, double> m_aptWeights; // display name -> weight
    std::shared_ptr<const RatingSnapshot> m_ratingSnapshot;
};

} // namespace fm
