#include "SquadBuilder.h"

#include "AppConfig.h"
#include "Assignment.h"
#include "BridgeAssignment.h"
#include "PitchGeometry.h"
#include "RatingSnapshot.h"
#include "MinCostFlow.h"
#include "Constants.h"
#include "Definitions.h"
#include "TalentEngine.h"
#include "Utils.h"

#include <algorithm>
#include <functional>
#include <numeric>
#include <memory>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>

namespace fm {

namespace {

struct Candidate {
    const Player *player = nullptr;
    double rating = 0.0;
    QString apt;
    double score = 0.0;
};

// A primary role pins the player to that role — but only while it is still
// assigned; a stale one must not lock him out everywhere.
bool pinnedToOtherRole(const Player &player, const QString &role)
{
    return !player.primaryRole.isEmpty() && player.primaryRole != role
           && player.assignedRoles.contains(player.primaryRole);
}

// Two-phase rule (FM26+): the pin only binds within the primary role's own
// phase. In the other phase the player stays free for any role. `phase` is the
// phase the role is played in ("ip", "oop" or "both" for a one-line-up role).
// Starting XI, B-team and depth options all go through this one rule.
bool pinnedOutInPhase(const Player &player, const QString &role, const QString &phase,
                      const Definitions &definitions)
{
    if (!pinnedToOtherRole(player, role))
        return false;
    const QString pinnedPhase = definitions.rolePhase(player.primaryRole);
    return pinnedPhase == phase || pinnedPhase == QLatin1String("both")
           || phase == QLatin1String("both");
}

// Legacy youth checks parse the TEXT age and fall back to 99 when it is not a
// plain digit string; our migrator stores unparseable ages as 0.
inline int effectiveAge(const Player &p)
{
    return p.age > 0 ? p.age : 99;
}

} // namespace

SquadBuilder::SquadBuilder(const Definitions &definitions, const AppConfig &config)
    : m_definitions(definitions)
    , m_config(config)
{
    reloadConfig();
}

void SquadBuilder::reloadConfig()
{
    m_maxDepthRoles = m_config.squadManagementSetting(QStringLiteral("max_roles_per_depth_player"));
    m_minLoanTalent = m_config.squadManagementSetting(QStringLiteral("min_loan_talent_score"));
    m_minLoanAge = m_config.squadManagementSetting(QStringLiteral("min_loan_age"));
    m_youthLoanOverAge = m_config.squadManagementSetting(QStringLiteral("youth_loan_over_age"));
    m_outfielderCap = m_config.ageThreshold(QStringLiteral("outfielder"));
    m_goalkeeperCap = m_config.ageThreshold(QStringLiteral("goalkeeper"));
    m_naturalPosMultiplier = m_config.selectionBonus(QStringLiteral("natural_position"));
    m_offPositionFactor = m_config.offPositionFactor();
    m_familiarity = m_config.familiarityCurve();
    m_sideRules = m_config.sideSwitchRules();
    m_familiarityTieTolerance = m_config.familiarityTieTolerance();

    m_aptWeights.clear();
    for (const QString &apt : fieldPlayerAptOptions())
        m_aptWeights.insert(apt, m_config.aptWeight(apt));
    for (const QString &apt : gkAptOptions())
        m_aptWeights.insert(apt, m_config.aptWeight(apt));

}

double SquadBuilder::bestDwrsForPlayer(const Player &player, const RoleRatings &ratings)
{
    double best = 0.0;
    for (const QString &role : player.assignedRoles) {
        const double rating = ratings.value(role).value(player.uid, 0.0);
        if (rating > best)
            best = rating;
    }
    return best;
}

SquadResult SquadBuilder::calculateSquadAndSurplus(const std::vector<const Player *> &pool,
                                                   const QHash<QString, QString> &positions,
                                                   const QStringList &slotOrder,
                                                   const RoleRatings &ratings,
                                                   bool applyAptWeight,
                                                   const XiLimit &xiLimit) const
{
    SquadResult result;

    // Parse every player's position string exactly once (legacy optimization,
    // and identical eligibility semantics).
    QHash<QString, QSet<QString>> parsedPositions;
    parsedPositions.reserve(static_cast<int>(pool.size()));
    for (const Player *p : pool)
        parsedPositions.insert(p->uid, parsePositionString(p->positionRaw));

    const auto &slotToGamePositions = tacticalSlotToGamePositions(m_definitions.fmVersionId());

    // All eligible candidates for one tactical slot, best score first.
    // std::stable_sort + pool order replicates Python's stable sorted().
    const auto buildCandidates = [&](const QString &slot, const QString &role,
                                     const std::vector<const Player *> &available) {
        const QStringList allowedList = slotToGamePositions.value(slot);
        const QSet<QString> allowed(allowedList.begin(), allowedList.end());
        const QHash<QString, double> roleRatings = ratings.value(role);

        std::vector<Candidate> candidates;
        for (const Player *player : available) {
            const QSet<QString> &playerPositions = parsedPositions[player->uid];
            if (!playerPositions.intersects(allowed))
                continue;
            if (pinnedToOtherRole(*player, role))
                continue;
            const double rating = roleRatings.value(player->uid, 0.0);
            if (rating <= 0.0)
                continue;
            const QString apt = player->agreedPlayingTime.isEmpty()
                                    ? QStringLiteral("None")
                                    : player->agreedPlayingTime;
            const double aptWeight =
                applyAptWeight ? m_aptWeights.value(apt, 1.0) : 1.0;
            double naturalBonus = 1.0;
            for (const QString &np : player->effectiveNaturalPositions()) {
                if (allowed.contains(np)) {
                    naturalBonus = m_naturalPosMultiplier;
                    break;
                }
            }
            candidates.push_back({player, rating, apt, rating * aptWeight * naturalBonus});
        }
        std::stable_sort(candidates.begin(), candidates.end(),
                         [](const Candidate &a, const Candidate &b) { return a.score > b.score; });
        return candidates;
    };

    // --- Starting XI + B-team: one exact optimisation ---
    // Both teams are filled together as an assignment problem (every player at
    // most once, one player per slot) and solved exactly by the Hungarian
    // method (Assignment::solveMinCost) — a proven optimum, not a heuristic.
    // Priorities, strictly in this order:
    //   1. as many starting-XI slots filled as possible,
    //   2. the highest starting-XI total score,
    //   3. as many B-team slots filled as possible,
    //   4. the highest B-team total score.
    // The XI is never weakened for the B-team; among equally strong XIs the one
    // leaving the strongest B-team wins (a versatile player starts where his
    // absence from the B-team costs least).
    const int slotCount = static_cast<int>(slotOrder.size());
    const int rowCount = 2 * slotCount; // XI rows, then B-team rows

    // Exact pruning: in an optimal solution every slot holds one of its best
    // rowCount candidates — with only rowCount - 1 other slots competing, a
    // better unassigned one would always be left over to swap in.
    std::vector<std::vector<Candidate>> slotCandidates;
    slotCandidates.reserve(static_cast<size_t>(slotCount));
    std::vector<const Player *> columnPlayers;
    QHash<const Player *, int> columnOf;
    double maxScore = 0.0;
    for (const QString &slot : slotOrder) {
        std::vector<Candidate> cands = buildCandidates(slot, positions.value(slot), pool);
        if (cands.size() > static_cast<size_t>(rowCount))
            cands.resize(static_cast<size_t>(rowCount));
        for (const Candidate &c : cands) {
            if (!columnOf.contains(c.player)) {
                columnOf.insert(c.player, static_cast<int>(columnPlayers.size()));
                columnPlayers.push_back(c.player);
            }
            maxScore = std::max(maxScore, c.score);
        }
        slotCandidates.push_back(std::move(cands));
    }

    // Integer weights make the priorities exact: no amount of a lower level can
    // outweigh one step of a higher one. Scores are kept to 1e-4 (coarser only
    // if absurd weights would overflow 64 bits).
    double scale = 1e4;
    std::int64_t q = 0, bFill = 0, xiScore = 0, xiFill = 0;
    for (;;) {
        q = std::llround(maxScore * scale) + 1;    // > any single score
        bFill = slotCount * q + 1;                 // > any B-team total
        xiScore = slotCount * (bFill + q) + 1;     // > any B-team fill + total
        if (static_cast<double>(slotCount) * q * xiScore * slotCount < 1e18 || scale <= 1.0)
            break;
        scale /= 10.0;
    }
    xiFill = slotCount * q * xiScore + xiScore; // > any XI total + B-team part

    // Minimisation: cost = -value. Unlisted pairs (ineligible player) and the
    // spare columns cost 0, which is how a slot stays empty. `penalty` is
    // added to a limited player's XI value (see XiLimit); 0 = no limit.
    const int columnCount = static_cast<int>(columnPlayers.size()) + rowCount;
    std::vector<std::vector<std::int64_t>> cost;
    const auto buildCost = [&](std::int64_t penalty) {
        cost.assign(static_cast<size_t>(rowCount),
                    std::vector<std::int64_t>(static_cast<size_t>(columnCount), 0));
        for (int k = 0; k < slotCount; ++k) {
            for (const Candidate &c : slotCandidates[static_cast<size_t>(k)]) {
                const std::int64_t score = std::llround(c.score * scale);
                const size_t column = static_cast<size_t>(columnOf.value(c.player));
                const bool limited = penalty > 0 && xiLimit.uids.contains(c.player->uid);
                // A penalty beyond the fill reward leaves the slot empty.
                const std::int64_t xiValue = xiFill + score * xiScore - (limited ? penalty : 0);
                cost[static_cast<size_t>(k)][column] = xiValue > 0 ? -xiValue : 0;
                cost[static_cast<size_t>(slotCount + k)][column] = -(bFill + score);
            }
        }
    };
    const auto limitedInXi = [&](const std::vector<int> &a) {
        int count = 0;
        for (int row = 0; row < slotCount; ++row) {
            const int column = a[static_cast<size_t>(row)];
            if (column >= 0 && column < static_cast<int>(columnPlayers.size())
                && cost[static_cast<size_t>(row)][static_cast<size_t>(column)] != 0
                && xiLimit.uids.contains(columnPlayers[static_cast<size_t>(column)]->uid))
                ++count;
        }
        return count;
    };
    buildCost(0);
    std::vector<int> assignment = Assignment::solveMinCost(cost);
    if (xiLimit.active() && limitedInXi(assignment) > xiLimit.max) {
        // Smallest penalty that keeps the cap (Lagrangian relaxation).
        std::int64_t lo = 0, hi = xiFill + (q + 1) * xiScore + 1;
        std::vector<int> best;
        while (lo + 1 < hi) {
            const std::int64_t mid = lo + (hi - lo) / 2;
            buildCost(mid);
            std::vector<int> trial = Assignment::solveMinCost(cost);
            if (limitedInXi(trial) <= xiLimit.max) {
                hi = mid;
                best = std::move(trial);
            } else {
                lo = mid;
            }
        }
        buildCost(hi);
        assignment = best.empty() ? Assignment::solveMinCost(cost) : std::move(best);
    }

    QHash<QString, XiCell> xi;
    QHash<QString, XiCell> bTeam;
    QSet<QString> takenUids;
    for (int row = 0; row < rowCount; ++row) {
        const int column = assignment[static_cast<size_t>(row)];
        if (column < 0 || column >= static_cast<int>(columnPlayers.size())
            || cost[static_cast<size_t>(row)][static_cast<size_t>(column)] == 0)
            continue; // slot left empty
        const int k = row % slotCount;
        const Player *player = columnPlayers[static_cast<size_t>(column)];
        for (const Candidate &c : slotCandidates[static_cast<size_t>(k)]) {
            if (c.player != player)
                continue;
            XiCell cell;
            cell.playerUid = player->uid;
            cell.name = player->name;
            cell.rating = std::trunc(c.rating); // legacy: f"{int(rating)}%"
            cell.apt = c.apt;
            (row < slotCount ? xi : bTeam).insert(slotOrder[k], cell);
            takenUids.insert(player->uid);
            break;
        }
    }
    std::vector<const Player *> depthPool;
    for (const Player *p : pool) {
        if (!takenUids.contains(p->uid))
            depthPool.push_back(p);
    }

    // Manual central-side preferences may break a rating tie even when the
    // roles differ. Re-evaluate both destinations, including eligibility and
    // bonuses, and keep the displayed ratings tied to the destination role.
    const auto applySidePreferences = [&](QHash<QString, XiCell> &team) {
        static const QList<QPair<QString, QString>> symmetricalPairs = {
            {QStringLiteral("DCL"), QStringLiteral("DCR")},
            {QStringLiteral("DMCL"), QStringLiteral("DMCR")},
            {QStringLiteral("MCL"), QStringLiteral("MCR")},
            {QStringLiteral("AMCL"), QStringLiteral("AMCR")},
            {QStringLiteral("STL"), QStringLiteral("STR")},
        };
        QHash<QString, const Player *> playerByUid;
        for (const Player *p : pool)
            playerByUid.insert(p->uid, p);

        const auto explicitSide = [](const Player *p) -> QString {
            if (p && (p->preferredSide == QLatin1String("Left")
                      || p->preferredSide == QLatin1String("Right")))
                return p->preferredSide;
            return QString();
        };

        for (const auto &[slotL, slotR] : symmetricalPairs) {
            if (!team.contains(slotL) || !team.contains(slotR))
                continue;
            const Player *playerL = playerByUid.value(team[slotL].playerUid);
            const Player *playerR = playerByUid.value(team[slotR].playerUid);
            if (!playerL || !playerR)
                continue;
            const QString prefL = explicitSide(playerL);
            const QString prefR = explicitSide(playerR);
            const int satisfiedNow = int(prefL == QLatin1String("Left"))
                                     + int(prefR == QLatin1String("Right"));
            const int satisfiedAfter = int(prefL == QLatin1String("Right"))
                                       + int(prefR == QLatin1String("Left"));
            if (satisfiedAfter <= satisfiedNow)
                continue;
            const auto leftNow = buildCandidates(slotL, positions.value(slotL), {playerL});
            const auto rightNow = buildCandidates(slotR, positions.value(slotR), {playerR});
            const auto leftAfter = buildCandidates(slotL, positions.value(slotL), {playerR});
            const auto rightAfter = buildCandidates(slotR, positions.value(slotR), {playerL});
            if (leftNow.empty() || rightNow.empty() || leftAfter.empty() || rightAfter.empty())
                continue;
            if (std::abs(leftNow[0].score + rightNow[0].score
                         - leftAfter[0].score - rightAfter[0].score) > 1e-9
                || std::abs(leftNow[0].rating + rightNow[0].rating
                            - leftAfter[0].rating - rightAfter[0].rating) > 1e-9)
                continue;
            std::swap(team[slotL], team[slotR]);
            team[slotL].rating = std::trunc(leftAfter[0].rating);
            team[slotR].rating = std::trunc(rightAfter[0].rating);
        }
    };
    applySidePreferences(xi);
    applySidePreferences(bTeam);

    // Fill unassigned slots with the default placeholder cell.
    for (const QString &slot : slotOrder) {
        if (!xi.contains(slot))
            xi.insert(slot, XiCell());
        if (!bTeam.contains(slot))
            bTeam.insert(slot, XiCell());
    }

    // --- Smart depth calculation ---
    QSet<QString> xiOrBTeamUids;
    for (const XiCell &cell : std::as_const(xi)) {
        if (cell.isFilled())
            xiOrBTeamUids.insert(cell.playerUid);
    }
    for (const XiCell &cell : std::as_const(bTeam)) {
        if (cell.isFilled())
            xiOrBTeamUids.insert(cell.playerUid);
    }

    QStringList uniqueRoles;
    for (const QString &slot : slotOrder) {
        const QString role = positions.value(slot);
        if (!uniqueRoles.contains(role))
            uniqueRoles.append(role);
    }
    fillDepthOptions(pool, xiOrBTeamUids, uniqueRoles, ratings, result);

    result.startingXi = std::move(xi);
    result.bTeam = std::move(bTeam);
    result.depthPool = std::move(depthPool);
    result.coreSquadUids = xiOrBTeamUids + result.depthPlayerUids;
    return result;
}

void SquadBuilder::fillDepthOptions(const std::vector<const Player *> &pool,
                                    const QSet<QString> &xiOrBTeamUids, const QStringList &roles,
                                    const RoleRatings &ratings, SquadResult &result) const
{
    std::vector<const Player *> availableDepth;
    for (const Player *p : pool) {
        if (!xiOrBTeamUids.contains(p->uid))
            availableDepth.push_back(p);
    }

    QHash<QString, QSet<QString>> rolesCoveredByPlayer;
    if (!availableDepth.empty()) {
        QStringList uniqueRoles = roles;
        std::sort(uniqueRoles.begin(), uniqueRoles.end());

        for (const QString &role : uniqueRoles) {
            const QHash<QString, double> roleRatings = ratings.value(role);
            std::vector<const Player *> sortedCandidates = availableDepth;
            // Same pin as the team selection: no depth option for another role
            // of the primary role's phase (a one-line-up role is "both", so
            // there the pin covers every other role as before).
            const QString phase = m_definitions.rolePhase(role);
            std::erase_if(sortedCandidates, [&](const Player *p) {
                return pinnedOutInPhase(*p, role, phase, m_definitions);
            });
            std::stable_sort(sortedCandidates.begin(), sortedCandidates.end(),
                             [&](const Player *a, const Player *b) {
                                 return roleRatings.value(a->uid, -1.0)
                                        > roleRatings.value(b->uid, -1.0);
                             });

            const Player *bestPick = nullptr;
            for (const Player *candidate : sortedCandidates) {
                const QSet<QString> covered = rolesCoveredByPlayer.value(candidate->uid);
                if (covered.contains(role) || covered.size() < m_maxDepthRoles) {
                    bestPick = candidate;
                    break;
                }
            }
            if (!bestPick && !sortedCandidates.empty())
                bestPick = sortedCandidates.front();

            if (bestPick) {
                const double rating = roleRatings.value(bestPick->uid, 0.0);
                if (rating > 0.0) {
                    DepthOption option;
                    option.playerUid = bestPick->uid;
                    option.name = bestPick->name;
                    option.rating = std::trunc(rating);
                    option.apt = bestPick->agreedPlayingTime;
                    option.age = bestPick->age;
                    result.bestDepthOptions[role] = {option};
                    result.depthPlayerUids.insert(bestPick->uid);
                    rolesCoveredByPlayer[bestPick->uid].insert(role);
                }
            }
        }
    }

}

SquadResult SquadBuilder::calculateSquadForTactic(const std::vector<const Player *> &pool,
                                                  const QString &tactic,
                                                  const RoleRatings &ratings,
                                                  bool applyAptWeight,
                                                  const Bridges &fixedBridges,
                                                  const XiLimit &xiLimit) const
{
    if (!m_definitions.isTwoPhaseTactic(tactic)) {
        return calculateSquadAndSurplus(pool, m_definitions.tacticRoles().value(tactic),
                                        m_definitions.tacticSlotOrder(tactic), ratings,
                                        applyAptWeight, xiLimit);
    }
    const TwoPhaseSquadResult twoPhase =
        calculateTwoPhaseSquad(pool, tactic, ratings, m_config.ipSharePercent() / 100.0,
                               applyAptWeight, fixedBridges, xiLimit);

    SquadResult result;
    result.twoPhase = true;
    result.valueOfUid = twoPhase.valueOfUid;
    result.slotsOfUid = twoPhase.slotsOfUid;
    // Slots of the line-up without ball (the base shape); the rating is the
    // player's value over both line-ups, so totals and averages compare
    // players and tactics fairly.
    QSet<QString> xiOrBTeamUids;
    const auto combine = [&](const QHash<QString, XiCell> &team, QHash<QString, XiCell> &out) {
        for (auto it = team.constBegin(); it != team.constEnd(); ++it) {
            XiCell cell = it.value();
            if (cell.isFilled()) {
                cell.rating = std::trunc(twoPhase.valueOfUid.value(cell.playerUid, cell.rating));
                xiOrBTeamUids.insert(cell.playerUid);
            }
            out.insert(it.key(), cell);
        }
    };
    combine(twoPhase.startingOop, result.startingXi);
    combine(twoPhase.bTeamOop, result.bTeam);

    const Definitions::TwoPhaseTactic &lineUps = m_definitions.twoPhaseTactics().value(tactic);
    QStringList roles;
    for (const QString &slot : lineUps.ipOrder)
        roles.append(lineUps.ip.value(slot));
    for (const QString &slot : lineUps.oopOrder)
        roles.append(lineUps.oop.value(slot));
    roles.removeDuplicates();
    fillDepthOptions(pool, xiOrBTeamUids, roles, ratings, result);

    result.depthPool = twoPhase.depthPool;
    result.coreSquadUids = xiOrBTeamUids + result.depthPlayerUids;
    return result;
}

DevelopmentSquads SquadBuilder::calculateDevelopmentSquads(
    const std::vector<const Player *> &secondTeamPlayers,
    const std::vector<const Player *> &firstTeamRemnants,
    const QHash<QString, QString> &positions, const QStringList &slotOrder,
    const RoleRatings &ratings, const QSet<QString> &depthPlayerUids) const
{
    DevelopmentSquads result;

    // 1. Second team XI (falls back to the remnant pool without a second club).
    const std::vector<const Player *> &secondPool =
        !secondTeamPlayers.empty() ? secondTeamPlayers : firstTeamRemnants;
    const SquadResult secondSquad =
        calculateSquadAndSurplus(secondPool, positions, slotOrder, ratings);
    result.secondTeamXi = secondSquad.startingXi;

    QSet<QString> secondTeamUids;
    for (const XiCell &cell : std::as_const(result.secondTeamXi)) {
        if (cell.isFilled())
            secondTeamUids.insert(cell.playerUid);
    }

    // 2. Youth XI from young remnants not already in the second XI.
    std::vector<const Player *> youthPool;
    for (const Player *p : firstTeamRemnants) {
        if (secondTeamUids.contains(p->uid))
            continue;
        const int age = effectiveAge(*p);
        const int cap = p->isGoalkeeper() ? m_goalkeeperCap : m_outfielderCap;
        if (age <= cap)
            youthPool.push_back(p);
    }
    const SquadResult youthSquad =
        calculateSquadAndSurplus(youthPool, positions, slotOrder, ratings);
    result.youthXi = youthSquad.startingXi;

    QSet<QString> youthUids;
    for (const XiCell &cell : std::as_const(result.youthXi)) {
        if (cell.isFilled())
            youthUids.insert(cell.playerUid);
    }

    // 3. Definitive surplus: in neither XI and not kept as first-team depth.
    std::vector<const Player *> surplus;
    for (const Player *p : firstTeamRemnants) {
        if (!secondTeamUids.contains(p->uid) && !youthUids.contains(p->uid)
            && !depthPlayerUids.contains(p->uid))
            surplus.push_back(p);
    }

    // 4. Categorize surplus: young + promising -> loan, everyone else -> sell.
    //    A hard age floor applies: players below m_minLoanAge are never loaned
    //    out. Promising ones below it are simply kept without a suggestion;
    //    only genuinely unremarkable players are put up for sale.
    std::vector<std::pair<double, const Player *>> loanWithTalent;
    for (const Player *p : surplus) {
        const int age = effectiveAge(*p);
        const bool gk = p->isGoalkeeper();
        const int cap = gk ? m_goalkeeperCap : m_outfielderCap;
        const bool young = age <= cap;
        if (!young) {
            result.sellCandidates.push_back(p);
            continue;
        }
        const double bestDwrs = bestDwrsForPlayer(*p, ratings);
        const double talent = TalentEngine::talentForPlayer(m_definitions, *p, bestDwrs, cap);
        if (talent >= m_minLoanTalent) {
            if (age >= m_minLoanAge)
                loanWithTalent.push_back({talent, p});
            // else: promising but too young to loan -> keep, no suggestion.
        } else {
            result.sellCandidates.push_back(p);
        }
    }

    // 4b. Youth-XI regulars older than m_youthLoanOverAge who are not kept as
    //     first-team depth should not stagnate without minutes: propose the
    //     promising ones for loan too. This extends the loan list — the surplus
    //     loan candidates above stay in place, no one is removed.
    for (const Player *p : firstTeamRemnants) {
        if (!youthUids.contains(p->uid) || depthPlayerUids.contains(p->uid))
            continue;
        const int age = effectiveAge(*p);
        if (age <= m_youthLoanOverAge) // strictly older ("über 18")
            continue;
        const bool gk = p->isGoalkeeper();
        const int cap = gk ? m_goalkeeperCap : m_outfielderCap;
        const double bestDwrs = bestDwrsForPlayer(*p, ratings);
        const double talent = TalentEngine::talentForPlayer(m_definitions, *p, bestDwrs, cap);
        if (talent >= m_minLoanTalent)
            loanWithTalent.push_back({talent, p});
    }

    std::stable_sort(loanWithTalent.begin(), loanWithTalent.end(),
                     [](const auto &a, const auto &b) { return a.first > b.first; });
    for (const auto &[talent, p] : loanWithTalent)
        result.loanCandidates.push_back(p);

    std::stable_sort(result.sellCandidates.begin(), result.sellCandidates.end(),
                     [](const Player *a, const Player *b) {
                         return getLastName(a->name) < getLastName(b->name);
                     });

    return result;
}

TwoPhaseSquadResult SquadBuilder::calculateTwoPhaseSquad(const std::vector<const Player *> &pool,
                                                         const QString &tactic,
                                                         const RoleRatings &ratings,
                                                         double ipShare,
                                                         bool applyAptWeight,
                                                         const QHash<QString, QPair<QString, QString>> &fixedBridges,
                                                         const XiLimit &xiLimit,
                                                         const QHash<QString, QPair<QString, QString>> &bTeamBridges) const
{
    TwoPhaseSquadResult result;
    const auto tacticIt = m_definitions.twoPhaseTactics().constFind(tactic);
    if (tacticIt == m_definitions.twoPhaseTactics().constEnd()) {
        result.depthPool = pool;
        return result;
    }
    const Definitions::TwoPhaseTactic &lineUps = tacticIt.value();
    ipShare = std::clamp(ipShare, 0.0, 1.0);
    const auto anchorsFor = [&](const QStringList &slotOrder) {
        QHash<QString, QStringList> layout;
        const auto &geometry = pitchGeometry(m_definitions.fmVersionId());
        for (const QString &slot : slotOrder)
            layout[geometry.slotPositions.value(slot).stratum].append(slot);
        return slotAnchors(m_definitions.fmVersionId(), layout);
    };
    const auto ipAnchors = anchorsFor(lineUps.ipOrder);
    const auto oopAnchors = anchorsFor(lineUps.oopOrder);
    const auto preferredSide = [](const Player &player, const QString &slot) {
        static const QStringList left{QStringLiteral("DCL"), QStringLiteral("DMCL"),
                                      QStringLiteral("MCL"), QStringLiteral("AMCL"),
                                      QStringLiteral("STL")};
        static const QStringList right{QStringLiteral("DCR"), QStringLiteral("DMCR"),
                                       QStringLiteral("MCR"), QStringLiteral("AMCR"),
                                       QStringLiteral("STR")};
        return int((player.preferredSide == QLatin1String("Left") && left.contains(slot))
                   || (player.preferredSide == QLatin1String("Right") && right.contains(slot)));
    };

    QHash<QString, QSet<QString>> parsedPositions;
    for (const Player *p : pool)
        parsedPositions.insert(p->uid, parsePositionString(p->positionRaw));
    const auto &slotToGamePositions = tacticalSlotToGamePositions(m_definitions.fmVersionId());

    // Pinned to his primary role: in that role's phase the player may only
    // take slots of exactly that role.
    const auto pinnedOut = [&](const Player &player, const QString &role, const QString &phase) {
        return pinnedOutInPhase(player, role, phase, m_definitions);
    };

    struct Option {
        double rating = 0.0; // DWRS of the slot's role
        double score = 0.0;  // rating x playing-time weight x natural bonus
        QString apt;
        bool offPosition = false; // stand-in without the slot's position
        double positionFactor = 1.0; // familiarity curve or off-position factor
        int familiarity = 0; // 1-20 with the slot's positions (20 = in goal or listed without values)
    };
    // Game positions per slot, built once per call (not per player).
    QHash<QString, QStringList> allowedBySlot;
    for (const QStringList *order : {&lineUps.ipOrder, &lineUps.oopOrder}) {
        for (const QString &slot : *order) {
            if (!allowedBySlot.contains(slot))
                allowedBySlot.insert(slot, slot == QLatin1String("GK")
                                               ? QStringList{QStringLiteral("GK")}
                                               : slotToGamePositions.value(slot));
        }
    }
    // Ratings of roles the player has not been assigned, once per call.
    QHash<QPair<QString, QString>, double> computed;
    const auto ratingOf = [&](const Player &player, const QString &role) {
        const double stored = ratings.value(role).value(player.uid, 0.0);
        if (stored > 0.0 || !m_ratingSnapshot)
            return stored;
        const QPair<QString, QString> key{player.uid, role};
        const auto it = computed.constFind(key);
        if (it != computed.cend())
            return it.value();
        double value = 0.0;
        if (m_ratingSnapshot->hasRole(role)) {
            const CurveScore score = m_ratingSnapshot->evaluate(player, role);
            if (score.normalized)
                value = *score.normalized;
        }
        computed.insert(key, value);
        return value;
    };
    // Score of `player` in `slot` (role from `lineUp`), or nothing if ineligible.
    // A slot outside the player's positions is a stand-in: the off-position
    // factor lowers its score (0 = closed). Goalkeepers stay in goal and
    // nobody else goes there.
    const auto option = [&](const Player &player, const QString &slot,
                            const QHash<QString, QString> &lineUp,
                            const QString &phase) -> std::optional<Option> {
        const QSet<QString> &own = parsedPositions[player.uid];
        const QStringList &allowed = allowedBySlot[slot];
        const bool fits = std::any_of(allowed.cbegin(), allowed.cend(),
                                      [&](const QString &position) { return own.contains(position); });
        // Familiarity with the slot's positions (FM27 save): the best value
        // among them sets the factor (curve), below its lowest value the slot
        // is closed. Unknown values (exports): a stand-in gets the off-position
        // factor. Goalkeepers stay strict either way.
        const bool goalkeeper = slot == QLatin1String("GK")
                                || own.contains(QStringLiteral("GK")) || own.isEmpty();
        const bool rated = PositionFamiliarity::known(player.positionRatings);
        double positionFactor = 1.0;
        if (!fits) {
            if (goalkeeper)
                return std::nullopt;
            positionFactor = rated ? m_familiarity.factor(PositionFamiliarity::best(player.positionRatings, allowed))
                                   : m_offPositionFactor;
            if (positionFactor <= 0.0)
                return std::nullopt;
        } else if (rated && !goalkeeper) {
            const int best = PositionFamiliarity::best(player.positionRatings, allowed);
            if (best > 0)
                positionFactor = m_familiarity.factor(best);
            if (positionFactor <= 0.0)
                return std::nullopt;
        }
        const QString role = lineUp.value(slot);
        if (pinnedOut(player, role, phase))
            return std::nullopt;
        const double rating = ratingOf(player, role);
        if (rating <= 0.0)
            return std::nullopt;
        Option o;
        o.rating = rating;
        // Shown as a stand-in: with familiarity values whenever they lower his
        // value, otherwise when the slot is outside his listed positions.
        o.offPosition = rated && !goalkeeper ? positionFactor < 1.0 : !fits;
        o.positionFactor = positionFactor;
        o.familiarity = goalkeeper ? 20
                        : rated    ? PositionFamiliarity::best(player.positionRatings, allowed)
                        : fits     ? 20
                                   : 0;
        o.apt = player.agreedPlayingTime.isEmpty() ? QStringLiteral("None")
                                                   : player.agreedPlayingTime;
        const double aptWeight = applyAptWeight ? m_aptWeights.value(o.apt, 1.0) : 1.0;
        double naturalBonus = 1.0;
        if (fits) {
            for (const QString &np : player.effectiveNaturalPositions()) {
                if (allowed.contains(np)) {
                    naturalBonus = m_naturalPosMultiplier;
                    break;
                }
            }
        }
        o.score = rating * aptWeight * naturalBonus * positionFactor;
        return o;
    };

    // One team: min-cost flow source -> ip slot -> player -> oop slot -> sink.
    // Each unit of flow places one player in both line-ups. A fixed reward per
    // placed player (split over his two edges) outweighs any score, so the
    // most players are placed first, then the value is maximal.
    // Manual bridges (starting XI only): a fixed player may take only his
    // fixed slot in that phase, nobody else may take it.
    using Bridges = QHash<QString, QPair<QString, QString>>;
    const auto pickTeam = [&](const std::vector<const Player *> &available,
                              QHash<QString, XiCell> &ipTeam, QHash<QString, XiCell> &oopTeam,
                              const Bridges &fixed, const XiLimit &limit, double &bridgeLoss) {
        QSet<QString> fixedIp, fixedOop;
        for (auto it = fixed.cbegin(); it != fixed.cend(); ++it) {
            if (!it->first.isEmpty())
                fixedIp.insert(it->first);
            if (!it->second.isEmpty())
                fixedOop.insert(it->second);
        }
        const auto allowed = [&](const Player &player, const QString &slot, bool ipPhase) {
            const auto own = fixed.constFind(player.uid);
            const QString mine = own == fixed.cend() ? QString()
                                                     : (ipPhase ? own->first : own->second);
            if (!mine.isEmpty())
                return slot == mine;
            return !(ipPhase ? fixedIp : fixedOop).contains(slot);
        };
        const QStringList &ipSlots = lineUps.ipOrder;
        const QStringList &oopSlots = lineUps.oopOrder;
        const int nIp = static_cast<int>(ipSlots.size());
        const int nOop = static_cast<int>(oopSlots.size());
        const int nPlayers = static_cast<int>(available.size());
        constexpr double kScale = 1e4;
        // > the largest possible total of scaled scores (11 x 2 x 100 x weights).
        double maxScore = 0.0;
        std::vector<std::vector<std::optional<Option>>> ipOpt(static_cast<size_t>(nPlayers)),
            oopOpt(static_cast<size_t>(nPlayers));
        for (int p = 0; p < nPlayers; ++p) {
            const Player &player = *available[static_cast<size_t>(p)];
            for (const QString &slot : ipSlots) {
                ipOpt[static_cast<size_t>(p)].push_back(
                    allowed(player, slot, true)
                        ? option(player, slot, lineUps.ip, QStringLiteral("ip"))
                        : std::nullopt);
                if (ipOpt[static_cast<size_t>(p)].back())
                    maxScore = std::max(maxScore, ipOpt[static_cast<size_t>(p)].back()->score);
            }
            for (const QString &slot : oopSlots) {
                oopOpt[static_cast<size_t>(p)].push_back(
                    allowed(player, slot, false)
                        ? option(player, slot, lineUps.oop, QStringLiteral("oop"))
                        : std::nullopt);
                if (oopOpt[static_cast<size_t>(p)].back())
                    maxScore = std::max(maxScore, oopOpt[static_cast<size_t>(p)].back()->score);
            }
        }
        // Strictly in this order: most players placed, fewest side switches
        // the rules forbid (only taken when a place would stay empty
        // otherwise), highest value. scoreCap > any team total, including the
        // familiarity reward of the tie rule below.
        const int maxSlots = std::max(nIp, nOop);
        const std::int64_t scoreCap =
            std::llround(maxScore * kScale + 20.0 * kScale * m_familiarityTieTolerance) * 2 * maxSlots + 1;
        const std::int64_t crossPenalty = scoreCap;
        const std::int64_t halfReward = crossPenalty * maxSlots + scoreCap;

        // Lanes (side switches, SideSwitch): every lane of a player joins a set
        // of slots with the ball to a set of slots without it so that each
        // pair in it is allowed. Without restrictions, and for players with a
        // manual bridge, one lane takes every pair (the plain flow).
        struct Lane {
            std::vector<bool> ip;
            std::vector<bool> oop;
            bool forbidden = false; // any pair, at crossPenalty: never leave a place empty
        };
        std::vector<std::vector<Lane>> lanes(static_cast<size_t>(nPlayers));
        std::vector<bool> freeSides(static_cast<size_t>(nPlayers), true);
        for (int p = 0; p < nPlayers; ++p) {
            const auto &ipRow = ipOpt[static_cast<size_t>(p)];
            const auto &oopRow = oopOpt[static_cast<size_t>(p)];
            const bool anyIp = std::any_of(ipRow.cbegin(), ipRow.cend(),
                                           [](const auto &o) { return o.has_value(); });
            const bool anyOop = std::any_of(oopRow.cbegin(), oopRow.cend(),
                                            [](const auto &o) { return o.has_value(); });
            if (!anyIp || !anyOop)
                continue; // must fit both line-ups
            const bool free = m_sideRules.unrestricted()
                              || fixed.contains(available[static_cast<size_t>(p)]->uid);
            freeSides[static_cast<size_t>(p)] = free;
            std::vector<Lane> &own = lanes[static_cast<size_t>(p)];
            for (int j = 0; j < nOop; ++j) {
                if (!oopRow[static_cast<size_t>(j)])
                    continue;
                std::vector<bool> mask(static_cast<size_t>(nIp), false);
                bool any = false;
                for (int k = 0; k < nIp; ++k) {
                    const bool ok = ipRow[static_cast<size_t>(k)].has_value()
                                    && (free || SideSwitch::allows(m_sideRules, ipSlots[k], oopSlots[j]));
                    mask[static_cast<size_t>(k)] = ok;
                    any |= ok;
                }
                if (!any)
                    continue;
                auto it = std::find_if(own.begin(), own.end(),
                                       [&](const Lane &lane) { return lane.ip == mask; });
                if (it == own.end()) {
                    own.push_back({mask, std::vector<bool>(static_cast<size_t>(nOop), false)});
                    it = own.end() - 1;
                }
                it->oop[static_cast<size_t>(j)] = true;
            }
            if (!free) {
                bool restricted = false;
                for (int k = 0; k < nIp && !restricted; ++k)
                    for (int j = 0; j < nOop && !restricted; ++j)
                        restricted = ipRow[static_cast<size_t>(k)] && oopRow[static_cast<size_t>(j)]
                                     && !SideSwitch::allows(m_sideRules, ipSlots[k], oopSlots[j]);
                if (restricted) {
                    Lane any{std::vector<bool>(static_cast<size_t>(nIp)),
                             std::vector<bool>(static_cast<size_t>(nOop)), true};
                    for (int k = 0; k < nIp; ++k)
                        any.ip[static_cast<size_t>(k)] = ipRow[static_cast<size_t>(k)].has_value();
                    for (int j = 0; j < nOop; ++j)
                        any.oop[static_cast<size_t>(j)] = oopRow[static_cast<size_t>(j)].has_value();
                    own.push_back(std::move(any));
                }
            }
        }
        int laneCount = 0;
        for (const auto &own : lanes)
            laneCount += static_cast<int>(own.size());

        // One selection: per player (ip slot, oop slot), -1 = not placed.
        struct Solved {
            std::vector<std::pair<int, int>> place;
            std::int64_t cost = 0;
        };
        // Flow with lanes: source -> ip slot -> lane in -> lane out -> oop
        // slot -> sink. A fixed reward per placed player (split over his two
        // edges) outweighs any score, so the most players are placed first,
        // then the value is maximal. `penalty` is charged per placed player of
        // the limited group (XiLimit), `lambda` rewards familiarity (scaled
        // units per point, the tie rule). A player may use only the lanes
        // `allow` leaves open; *conflict receives a player who uses more than
        // one lane (-1 = none) and *conflictLane one of them.
        using Allow = std::vector<std::vector<bool>>;
        const int ipBase = 2;
        const int oopBase = ipBase + nIp;
        const int laneBase = oopBase + nOop;
        const auto relax = [&](std::int64_t penalty, double lambda, const Allow &allow,
                               int *conflict, int *conflictLane, bool chargeCross = true) {
            MinCostFlow flow(laneBase + 2 * laneCount);
            for (int k = 0; k < nIp; ++k)
                flow.addEdge(0, ipBase + k, 1, 0);
            for (int j = 0; j < nOop; ++j)
                flow.addEdge(oopBase + j, 1, 1, 0);
            struct LaneEdges {
                int p = 0;
                int lane = 0;
                int through = -1;
                std::vector<std::pair<int, int>> ip, oop; // (slot, edge)
            };
            std::vector<LaneEdges> laneEdges;
            int node = laneBase;
            for (int p = 0; p < nPlayers; ++p) {
                const auto &own = lanes[static_cast<size_t>(p)];
                const bool limited =
                    penalty > 0 && limit.uids.contains(available[static_cast<size_t>(p)]->uid);
                for (int l = 0; l < static_cast<int>(own.size()); ++l) {
                    const int in = node++;
                    const int out = node++;
                    if (!allow[static_cast<size_t>(p)][static_cast<size_t>(l)])
                        continue;
                    LaneEdges edges;
                    edges.p = p;
                    edges.lane = l;
                    const Lane &lane = own[static_cast<size_t>(l)];
                    edges.through = flow.addEdge(in, out, 1,
                                                 (limited ? penalty : 0)
                                                     + (lane.forbidden && chargeCross ? crossPenalty : 0));
                    for (int k = 0; k < nIp; ++k) {
                        if (!lane.ip[static_cast<size_t>(k)])
                            continue;
                        const Option &o = *ipOpt[static_cast<size_t>(p)][static_cast<size_t>(k)];
                        edges.ip.push_back({k, flow.addEdge(ipBase + k, in, 1,
                                                             -(halfReward
                                                               + std::llround(ipShare * (o.score * kScale
                                                                                         + lambda * o.familiarity))))});
                    }
                    for (int j = 0; j < nOop; ++j) {
                        if (!lane.oop[static_cast<size_t>(j)])
                            continue;
                        const Option &o = *oopOpt[static_cast<size_t>(p)][static_cast<size_t>(j)];
                        edges.oop.push_back({j, flow.addEdge(out, oopBase + j, 1,
                                                              -(halfReward
                                                                + std::llround((1.0 - ipShare)
                                                                               * (o.score * kScale
                                                                                  + lambda * o.familiarity))))});
                    }
                    laneEdges.push_back(std::move(edges));
                }
            }
            Solved solved;
            solved.cost = flow.solve(0, 1, std::min(nIp, nOop)).second;
            solved.place.assign(static_cast<size_t>(nPlayers), {-1, -1});
            *conflict = -1;
            for (const LaneEdges &edges : laneEdges) {
                if (flow.flowOn(edges.through) <= 0)
                    continue;
                auto &place = solved.place[static_cast<size_t>(edges.p)];
                if (place.first >= 0 && *conflict < 0) {
                    *conflict = edges.p;
                    *conflictLane = edges.lane;
                }
                for (const auto &[k, e] : edges.ip)
                    if (flow.flowOn(e) > 0)
                        place.first = k;
                for (const auto &[j, e] : edges.oop)
                    if (flow.flowOn(e) > 0)
                        place.second = j;
            }
            return solved;
        };
        // Exact selection under the lanes: branch on a player who uses two
        // lanes (only this lane / every other lane), prune by the relaxed
        // cost. Conflicts are rare, a budget keeps odd cases bounded.
        // Without rules: a player's "any pair" lane alone, where he has one.
        Allow freeOnly(static_cast<size_t>(nPlayers));
        bool anyForbidden = false;
        for (int p = 0; p < nPlayers; ++p) {
            const auto &own = lanes[static_cast<size_t>(p)];
            const bool hasAny = std::any_of(own.cbegin(), own.cend(),
                                            [](const Lane &lane) { return lane.forbidden; });
            anyForbidden |= hasAny;
            auto &mine = freeOnly[static_cast<size_t>(p)];
            mine.resize(own.size());
            for (size_t l = 0; l < own.size(); ++l)
                mine[l] = !hasAny || own[l].forbidden;
        }
        const auto respectsRules = [&](const Solved &s) {
            for (int p = 0; p < nPlayers; ++p) {
                const auto [k, j] = s.place[static_cast<size_t>(p)];
                if (k >= 0 && j >= 0 && !freeSides[static_cast<size_t>(p)]
                    && !SideSwitch::allows(m_sideRules, ipSlots[k], oopSlots[j]))
                    return false;
            }
            return true;
        };
        // The lanes that cross the rules are only opened when the team would
        // otherwise stay smaller than without any rules.
        bool fallback = false;
        const auto solveWith = [&](std::int64_t penalty, double lambda) {
            Allow all(static_cast<size_t>(nPlayers));
            for (int p = 0; p < nPlayers; ++p) {
                const auto &own = lanes[static_cast<size_t>(p)];
                auto &mine = all[static_cast<size_t>(p)];
                mine.resize(own.size());
                for (size_t l = 0; l < own.size(); ++l)
                    mine[l] = fallback || !own[l].forbidden;
            }
            if (anyForbidden) {
                // Fast path: the best team without rules already keeps them
                // (the usual case) -- then it is also the best with them.
                int conflict = -1;
                int conflictLane = -1;
                Solved unrestricted = relax(penalty, lambda, freeOnly, &conflict, &conflictLane, false);
                if (respectsRules(unrestricted))
                    return unrestricted;
            }
            std::optional<Solved> best;
            int budget = 256;
            std::function<void(const Allow &)> branch = [&](const Allow &allow) {
                if (budget-- <= 0)
                    return;
                int conflict = -1;
                int conflictLane = -1;
                Solved relaxed = relax(penalty, lambda, allow, &conflict, &conflictLane);
                if (best && relaxed.cost >= best->cost)
                    return;
                if (conflict < 0) {
                    best = std::move(relaxed);
                    return;
                }
                Allow only = allow;
                auto &mine = only[static_cast<size_t>(conflict)];
                std::fill(mine.begin(), mine.end(), false);
                mine[static_cast<size_t>(conflictLane)] = true;
                branch(only);
                Allow others = allow;
                others[static_cast<size_t>(conflict)][static_cast<size_t>(conflictLane)] = false;
                branch(others);
            };
            branch(all);
            if (!best) {
                // Budget spent without a feasible selection: one lane each.
                Allow single = all;
                for (auto &mine : single)
                    for (size_t l = 1; l < mine.size(); ++l)
                        mine[l] = false;
                int conflict = -1;
                int conflictLane = -1;
                best = relax(penalty, lambda, single, &conflict, &conflictLane);
            }
            return *best;
        };
        const auto limitedPlaced = [&](const Solved &solved) {
            int count = 0;
            for (int p = 0; p < nPlayers; ++p) {
                if (solved.place[static_cast<size_t>(p)].first >= 0
                    && limit.uids.contains(available[static_cast<size_t>(p)]->uid))
                    ++count;
            }
            return count;
        };
        const auto placedIn = [&](const Solved &s) {
            return static_cast<int>(std::count_if(s.place.cbegin(), s.place.cend(),
                                                  [](const auto &place) { return place.first >= 0; }));
        };
        std::int64_t penalty = 0;
        Solved solved = solveWith(0, 0.0);
        if (anyForbidden) {
            int conflict = -1;
            int conflictLane = -1;
            if (placedIn(relax(0, 0.0, freeOnly, &conflict, &conflictLane, false)) > placedIn(solved)) {
                fallback = true;
                solved = solveWith(0, 0.0);
            }
        }
        if (limit.active() && limitedPlaced(solved) > limit.max) {
            // Smallest penalty that keeps the cap (Lagrangian relaxation); at
            // the upper end placing a limited player is never worth it.
            std::int64_t lo = 0;
            std::int64_t hi = 2 * halfReward + 2 * (std::llround(maxScore * kScale) + 1);
            std::optional<Solved> best;
            while (lo + 1 < hi) {
                const std::int64_t mid = lo + (hi - lo) / 2;
                Solved trial = solveWith(mid, 0.0);
                if (limitedPlaced(trial) <= limit.max) {
                    hi = mid;
                    best = std::move(trial);
                } else {
                    lo = mid;
                }
            }
            penalty = hi;
            solved = best ? std::move(*best) : solveWith(hi, 0.0);
        }

        // Tie rule: within the familiarity allowance (DWRS over the whole
        // team) the team whose players know their positions best wins. The
        // largest familiarity reward that keeps the team inside the allowance
        // (Lagrangian, as for the cap above).
        struct Totals {
            int placed = 0;
            double rating = 0.0;
            double score = 0.0;
            bool improvable = false;
        };
        const auto totalsOf = [&](const Solved &s) {
            Totals t;
            for (int p = 0; p < nPlayers; ++p) {
                const auto [k, j] = s.place[static_cast<size_t>(p)];
                if (k < 0 || j < 0)
                    continue;
                const Option &a = *ipOpt[static_cast<size_t>(p)][static_cast<size_t>(k)];
                const Option &b = *oopOpt[static_cast<size_t>(p)][static_cast<size_t>(j)];
                ++t.placed;
                t.rating += ipShare * a.rating + (1.0 - ipShare) * b.rating;
                t.score += ipShare * a.score + (1.0 - ipShare) * b.score;
                t.improvable |= a.familiarity < 20 || b.familiarity < 20;
            }
            return t;
        };
        const double tieTolerance = m_familiarityTieTolerance;
        const Totals base = totalsOf(solved);
        if (tieTolerance > 0.0 && base.improvable) {
            const auto withinAllowance = [&](const Solved &s) {
                const Totals t = totalsOf(s);
                return t.placed == base.placed && t.rating >= base.rating - tieTolerance - 1e-9
                       && t.score >= base.score - tieTolerance - 1e-9
                       && (!limit.active() || limitedPlaced(s) <= limit.max);
            };
            // One familiarity point is worth at most this much score (scaled).
            double lo = 0.0;
            double hi = kScale * tieTolerance;
            Solved top = solveWith(penalty, hi);
            const bool topWithin = withinAllowance(top);
            if (topWithin)
                solved = std::move(top);
            for (int step = 0; !topWithin && step < 5; ++step) {
                const double mid = (lo + hi) / 2.0;
                Solved trial = solveWith(penalty, mid);
                if (withinAllowance(trial)) {
                    lo = mid;
                    solved = std::move(trial);
                } else {
                    hi = mid;
                }
            }
        }

        std::vector<int> selected;
        std::vector<BridgeAssignment::Option> original;
        std::vector<std::vector<BridgeAssignment::Option>> bridgeOptions;
        const auto bridgeOption = [&](int p, int ip, int oop) {
            const Option &withBall = *ipOpt[p][ip];
            const Option &withoutBall = *oopOpt[p][oop];
            const QPointF delta = ipAnchors.value(ipSlots[ip]) - oopAnchors.value(oopSlots[oop]);
            return BridgeAssignment::Option{
                ip, oop,
                ipShare * withBall.rating + (1.0 - ipShare) * withoutBall.rating,
                ipShare * withBall.score + (1.0 - ipShare) * withoutBall.score,
                preferredSide(*available[p], ipSlots[ip]) + preferredSide(*available[p], oopSlots[oop]),
                std::hypot(delta.x() * 68.0, delta.y() * 105.0)};
        };
        for (int p = 0; p < nPlayers; ++p) {
            const auto [ipK, oopJ] = solved.place[static_cast<size_t>(p)];
            if (ipK < 0 || oopJ < 0)
                continue;
            selected.push_back(p);
            original.push_back(bridgeOption(p, ipK, oopJ));
            std::vector<BridgeAssignment::Option> choices;
            for (int ip = 0; ip < nIp; ++ip) {
                if (!ipOpt[p][ip])
                    continue;
                for (int oop = 0; oop < nOop; ++oop) {
                    if (oopOpt[p][oop]
                        && (freeSides[static_cast<size_t>(p)]
                            || SideSwitch::allows(m_sideRules, ipSlots[ip], oopSlots[oop])))
                        choices.push_back(bridgeOption(p, ip, oop));
                }
            }
            bridgeOptions.push_back(std::move(choices));
        }
        const auto refined = BridgeAssignment::refine(bridgeOptions, original, nIp, nOop,
                                                       m_config.bridgeTolerance());
        QSet<QString> taken;
        for (size_t index = 0; index < selected.size(); ++index) {
            const int p = selected[index];
            const Player &player = *available[p];
            const int ipK = refined[index].ip, oopJ = refined[index].oop;
            bridgeLoss += original[index].rating - refined[index].rating;
            const Option &ipO = *ipOpt[static_cast<size_t>(p)][static_cast<size_t>(ipK)];
            const Option &oopO = *oopOpt[static_cast<size_t>(p)][static_cast<size_t>(oopJ)];
            const auto cell = [&](const Option &o) {
                XiCell c;
                c.playerUid = player.uid;
                c.name = player.name;
                c.rating = std::trunc(o.rating);
                c.apt = o.apt;
                c.offPosition = o.offPosition;
                c.positionFactor = o.positionFactor;
                return c;
            };
            ipTeam.insert(ipSlots[ipK], cell(ipO));
            oopTeam.insert(oopSlots[oopJ], cell(oopO));
            result.slotsOfUid.insert(player.uid, {ipSlots[ipK], oopSlots[oopJ]});
            // A stand-in counts with the off-position factor.
            const auto shown = [&](const Option &o) {
                return o.rating * o.positionFactor;
            };
            result.valueOfUid.insert(player.uid,
                                     ipShare * shown(ipO) + (1.0 - ipShare) * shown(oopO));
            taken.insert(player.uid);
        }
        for (const QString &slot : ipSlots) {
            if (!ipTeam.contains(slot))
                ipTeam.insert(slot, XiCell());
        }
        for (const QString &slot : oopSlots) {
            if (!oopTeam.contains(slot))
                oopTeam.insert(slot, XiCell());
        }
        std::vector<const Player *> rest;
        for (const Player *p : available) {
            if (!taken.contains(p->uid))
                rest.push_back(p);
        }
        return rest;
    };

    const std::vector<const Player *> afterXi =
        pickTeam(pool, result.startingIp, result.startingOop, fixedBridges, xiLimit,
                 result.startingBridgeLoss);
    // B-team bridges only for players left after the starting XI: a fixed
    // slot of someone who now starts would otherwise block it for everybody.
    Bridges bFixed;
    for (const Player *p : afterXi) {
        const auto it = bTeamBridges.constFind(p->uid);
        if (it != bTeamBridges.cend())
            bFixed.insert(p->uid, *it);
    }
    result.depthPool = pickTeam(afterXi, result.bTeamIp, result.bTeamOop, bFixed, {},
                                result.bTeamBridgeLoss);
    return result;
}

double SquadBuilder::startingValue(const TwoPhaseSquadResult &squad)
{
    double total = 0.0;
    for (const XiCell &cell : squad.startingIp) {
        if (cell.isFilled())
            total += squad.valueOfUid.value(cell.playerUid);
    }
    return total;
}

double SquadBuilder::bTeamValue(const TwoPhaseSquadResult &squad)
{
    double total = 0.0;
    for (const XiCell &cell : squad.bTeamIp) {
        if (cell.isFilled())
            total += squad.valueOfUid.value(cell.playerUid);
    }
    return total;
}

QList<OutageCover> SquadBuilder::replacementPlans(const std::vector<const Player *> &pool,
                                                  const QString &tactic,
                                                  const RoleRatings &ratings, bool applyAptWeight,
                                                  const Bridges &fixedBridges,
                                                  const XiLimit &xiLimit, int maxPlans) const
{
    QList<OutageCover> covers;
    const bool twoPhase = m_definitions.isTwoPhaseTactic(tactic);
    if (!twoPhase && !m_definitions.tacticRoles().contains(tactic))
        return covers;
    const double ipShare = std::clamp(m_config.ipSharePercent() / 100.0, 0.0, 1.0);
    const QHash<QString, QString> positions = m_definitions.tacticRoles().value(tactic);
    const QStringList slotOrder = twoPhase ? m_definitions.twoPhaseTactics().value(tactic).ipOrder
                                           : m_definitions.tacticSlotOrder(tactic);

    // The starting XI of a pool: places, values and the total.
    struct Xi {
        QHash<QString, QPair<QString, QString>> places;
        QHash<QString, double> value;
        double total = 0.0;
    };
    const auto startingXi = [&](const std::vector<const Player *> &players,
                                const Bridges &fixed) {
        Xi xi;
        if (twoPhase) {
            const TwoPhaseSquadResult r = calculateTwoPhaseSquad(
                players, tactic, ratings, ipShare, applyAptWeight, fixed, xiLimit);
            for (const XiCell &cell : r.startingIp) {
                if (!cell.isFilled())
                    continue;
                xi.places.insert(cell.playerUid, r.slotsOfUid.value(cell.playerUid));
                xi.value.insert(cell.playerUid, r.valueOfUid.value(cell.playerUid));
            }
            xi.total = startingValue(r);
        } else {
            const SquadResult r = calculateSquadAndSurplus(players, positions, slotOrder,
                                                           ratings, applyAptWeight, xiLimit);
            for (auto it = r.startingXi.cbegin(); it != r.startingXi.cend(); ++it) {
                if (!it->isFilled())
                    continue;
                xi.places.insert(it->playerUid, {it.key(), it.key()});
                xi.value.insert(it->playerUid, it->rating);
                xi.total += it->rating;
            }
        }
        return xi;
    };
    // Manual bridges only bind players who are still in the pool.
    const auto bridgesFor = [&](const QSet<QString> &uids) {
        Bridges kept;
        for (auto it = fixedBridges.cbegin(); it != fixedBridges.cend(); ++it) {
            if (uids.contains(it.key()))
                kept.insert(it.key(), it.value());
        }
        return kept;
    };

    const Xi current = startingXi(pool, twoPhase ? fixedBridges : Bridges());
    std::vector<const Player *> bench;
    for (const Player *p : pool) {
        if (!current.places.contains(p->uid))
            bench.push_back(p);
    }
    // Upper bound of a player's value in any place of the tactic (his best
    // role DWRS per line-up over the slots his positions allow): no plan
    // can beat the sum.
    QHash<QString, double> upperBound;
    {
        const auto &slotToGamePositions = tacticalSlotToGamePositions(m_definitions.fmVersionId());
        QHash<QString, QSet<QString>> allowedOf;
        const auto bestOf = [&](const QString &uid, const QSet<QString> &own,
                                const QHash<QString, QString> &lineUp) {
            double best = 0.0;
            for (auto it = lineUp.cbegin(); it != lineUp.cend(); ++it) {
                auto allowed = allowedOf.constFind(it.key());
                if (allowed == allowedOf.cend()) {
                    const QStringList list = it.key() == QLatin1String("GK")
                                                 ? QStringList{QStringLiteral("GK")}
                                                 : slotToGamePositions.value(it.key());
                    allowed = allowedOf.insert(it.key(), QSet<QString>(list.begin(), list.end()));
                }
                if (own.intersects(*allowed))
                    best = std::max(best, ratings.value(it.value()).value(uid, 0.0));
            }
            return best;
        };
        const auto &lineUps = m_definitions.twoPhaseTactics().value(tactic);
        for (const Player *p : pool) {
            const QSet<QString> own = parsePositionString(p->positionRaw);
            upperBound.insert(p->uid,
                              twoPhase ? ipShare * bestOf(p->uid, own, lineUps.ip)
                                             + (1.0 - ipShare) * bestOf(p->uid, own, lineUps.oop)
                                       : bestOf(p->uid, own, positions));
        }
    }

    // Starters in pitch order of the line-up with ball.
    QStringList outOrder;
    for (const QString &slot : slotOrder) {
        for (auto it = current.places.cbegin(); it != current.places.cend(); ++it) {
            if (it->first == slot && !outOrder.contains(it.key()))
                outOrder.append(it.key());
        }
    }

    for (const QString &outUid : std::as_const(outOrder)) {
        OutageCover cover;
        cover.outUid = outUid;
        cover.outSlots = current.places.value(outUid);
        cover.outValue = current.value.value(outUid);
        cover.current = current.total;

        QSet<QString> rest;
        for (auto it = current.places.cbegin(); it != current.places.cend(); ++it) {
            if (it.key() != outUid)
                rest.insert(it.key());
        }
        const auto planFrom = [&](const Xi &xi, const QString &inUid) {
            ReplacementPlan plan;
            plan.inUid = inUid;
            plan.total = xi.total;
            if (!inUid.isEmpty()) {
                plan.inSlots = xi.places.value(inUid);
                plan.inValue = xi.value.value(inUid);
            }
            for (const QString &uid : std::as_const(outOrder)) {
                if (!rest.contains(uid))
                    continue;
                const auto from = current.places.value(uid);
                const auto to = xi.places.value(uid);
                if (from != to)
                    plan.moves.append({uid, from, to});
            }
            for (auto it = xi.places.cbegin(); it != xi.places.cend(); ++it) {
                if (it->first == cover.outSlots.first)
                    plan.coverIp = it.key();
                if (it->second == cover.outSlots.second)
                    plan.coverOop = it.key();
            }
            plan.complete = !inUid.isEmpty();
            return plan;
        };

        // Candidates by their upper bound, best first: once maxPlans complete
        // plans are found, nobody whose bound is below the weakest of them
        // can make the list (exact; ties are still evaluated).
        double restBound = 0.0;
        for (const QString &uid : std::as_const(rest))
            restBound += upperBound.value(uid);
        std::vector<int> order(bench.size());
        std::iota(order.begin(), order.end(), 0);
        std::stable_sort(order.begin(), order.end(), [&](int a, int b) {
            return upperBound.value(bench[static_cast<size_t>(a)]->uid)
                   > upperBound.value(bench[static_cast<size_t>(b)]->uid);
        });
        struct Ranked {
            ReplacementPlan plan;
            int benchIndex = 0;
        };
        QList<Ranked> ranked;
        std::vector<double> bestTotals; // complete plans found, best first
        const Bridges restBridges = twoPhase ? bridgesFor(rest) : Bridges();
        for (const int index : order) {
            const Player *candidate = bench[static_cast<size_t>(index)];
            if (static_cast<int>(bestTotals.size()) >= maxPlans
                && restBound + upperBound.value(candidate->uid)
                       < bestTotals[static_cast<size_t>(maxPlans - 1)] - 1e-6)
                break;
            QSet<QString> uids = rest;
            uids.insert(candidate->uid);
            std::vector<const Player *> trial;
            for (const Player *p : pool) {
                if (uids.contains(p->uid))
                    trial.push_back(p);
            }
            Xi xi = startingXi(trial, restBridges);
            // Exactly one extra player: he and every remaining starter play.
            if (xi.places.size() != uids.size())
                continue;
            bool anyMove = false;
            for (const QString &uid : std::as_const(rest))
                anyMove |= xi.places.value(uid) != current.places.value(uid);
            if (twoPhase && anyMove) {
                // Among equally good line-ups, the one where nobody else moves
                // (e.g. not a centre-back swapping sides for no gain).
                Bridges stay = restBridges;
                for (const QString &uid : std::as_const(rest))
                    stay.insert(uid, current.places.value(uid));
                const Xi still = startingXi(trial, stay);
                if (still.places.size() == uids.size() && still.total >= xi.total - 1e-6)
                    xi = still;
            }
            ranked.append({planFrom(xi, candidate->uid), index});
            bestTotals.insert(std::upper_bound(bestTotals.begin(), bestTotals.end(), xi.total,
                                               std::greater<double>()),
                              xi.total);
        }
        // Best whole-XI value first; on a tie the plan that moves fewer
        // starters; otherwise the bench order.
        std::sort(ranked.begin(), ranked.end(), [](const Ranked &a, const Ranked &b) {
            if (std::abs(a.plan.total - b.plan.total) > 1e-6)
                return a.plan.total > b.plan.total;
            if (a.plan.moves.size() != b.plan.moves.size())
                return a.plan.moves.size() < b.plan.moves.size();
            return a.benchIndex < b.benchIndex;
        });
        QList<ReplacementPlan> plans;
        for (const Ranked &r : std::as_const(ranked))
            plans.append(r.plan);
        if (plans.size() > maxPlans)
            plans.resize(std::max(1, maxPlans));
        if (plans.isEmpty()) {
            // Nobody fits: the others close ranks, one place stays empty.
            std::vector<const Player *> trial;
            for (const Player *p : pool) {
                if (rest.contains(p->uid))
                    trial.push_back(p);
            }
            plans.append(planFrom(startingXi(trial, twoPhase ? bridgesFor(rest) : Bridges()),
                                  QString()));
        }
        cover.plans = std::move(plans);
        covers.append(std::move(cover));
    }
    return covers;
}

QList<BridgeOption> SquadBuilder::bridgeOptions(const std::vector<const Player *> &pool,
                                                const QString &tactic, const RoleRatings &ratings,
                                                double ipShare, const Bridges &fixed,
                                                const QString &uid, bool ipPhase,
                                                bool applyAptWeight, const XiLimit &xiLimit,
                                                const Bridges &bTeamFixed) const
{
    QList<BridgeOption> options;
    const auto tacticIt = m_definitions.twoPhaseTactics().constFind(tactic);
    if (tacticIt == m_definitions.twoPhaseTactics().constEnd())
        return options;
    const TwoPhaseSquadResult current = calculateTwoPhaseSquad(
        pool, tactic, ratings, ipShare, applyAptWeight, fixed, xiLimit, bTeamFixed);
    const auto mine = current.slotsOfUid.constFind(uid);
    if (mine == current.slotsOfUid.cend())
        return options; // in neither team
    const auto inTeam = [&](const QHash<QString, XiCell> &team) {
        const XiCell cell = team.value(mine->first);
        return cell.playerUid == uid;
    };
    const bool bTeam = !inTeam(current.startingIp);
    if (bTeam && !inTeam(current.bTeamIp))
        return options;
    const Bridges &teamFixed = bTeam ? bTeamFixed : fixed;
    const QString oldSlot = ipPhase ? mine->first : mine->second;
    const QHash<QString, XiCell> &team = bTeam ? (ipPhase ? current.bTeamIp : current.bTeamOop)
                                               : (ipPhase ? current.startingIp : current.startingOop);
    const QStringList &order = ipPhase ? tacticIt->ipOrder : tacticIt->oopOrder;
    for (const QString &slot : order) {
        if (slot == oldSlot)
            continue;
        Bridges trial = teamFixed;
        auto own = *mine;
        (ipPhase ? own.first : own.second) = slot;
        // Whoever holds the slot moves to the player's old one (a swap).
        const QString other = team.value(slot).playerUid;
        if (!other.isEmpty()) {
            auto theirs = current.slotsOfUid.value(other);
            // Swap the same two players in both phases; roles stay at their slots.
            (ipPhase ? own.second : own.first) = ipPhase ? theirs.second : theirs.first;
            (ipPhase ? theirs.second : theirs.first) = ipPhase ? mine->second : mine->first;
            (ipPhase ? theirs.first : theirs.second) = oldSlot;
            trial.insert(other, theirs);
        }
        trial.insert(uid, own);
        const TwoPhaseSquadResult result =
            bTeam ? calculateTwoPhaseSquad(pool, tactic, ratings, ipShare, applyAptWeight, fixed,
                                           xiLimit, trial)
                  : calculateTwoPhaseSquad(pool, tactic, ratings, ipShare, applyAptWeight, trial,
                                           xiLimit, bTeamFixed);
        const auto placed = result.slotsOfUid.constFind(uid);
        if (placed == result.slotsOfUid.cend()
            || *placed != own
            || (!other.isEmpty() && result.slotsOfUid.value(other) != trial.value(other)))
            continue; // not possible (position missing)
        // A B-team move must not pull the player into the starting XI.
        if (bTeam && result.bTeamIp.value(own.first).playerUid != uid)
            continue;
        BridgeOption option;
        option.slot = slot;
        option.swapUid = other;
        option.bridges = trial;
        option.total = bTeam ? bTeamValue(result) : startingValue(result);
        option.bTeam = bTeam;
        options.append(option);
    }
    return options;
}

} // namespace fm
