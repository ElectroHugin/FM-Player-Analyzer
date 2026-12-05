#pragma once

#include "PageBase.h"

#include "core/SquadBuilder.h"

#include <QHash>
#include <QList>
#include <QPair>
#include <QSet>
#include <QStringList>

#include <vector>

class QCheckBox;
class QComboBox;
class QGroupBox;
class QHBoxLayout;
class QScrollArea;
class QLabel;
class QMenu;
class QPushButton;
class QStackedWidget;
class QTableWidget;
class QTabWidget;
class QToolButton;

namespace fm {

struct Player;
class SigningAdvisorTab;
class TacticPitchWidget;
class ThemeManager;
struct SquadResult;
struct DevelopmentSquads;
struct DepthOption;

// Best XI calculator: starting XI, B-team, depth options plus the youth /
// second-team development squads and surplus lists.
// Port of legacy best_position.py.
//
// With registration rules active the first team can be limited to the players
// who may play in a competition (its saved squad list plus those eligible
// without a slot); the development squads always look at the whole club.
//
// Players marked as long-term injured are left out of every squad unless the
// user plans them in; a table shows how the optimal line-up closes the gap.
//
// The signing advisor (SigningAdvisorTab) starts from the same squad. The
// page serves three navigation targets that share its controls: "best_xi"
// (first team), "best_xi_youth" (youth & second team) and "signing_advisor".
class BestXiPage : public PageBase
{
    Q_OBJECT

public:
    BestXiPage(AppContext &context, ThemeManager &theme, QWidget *parent = nullptr);

    void refresh() override;
    void releaseStoreRows() override;
    void showSection(const QString &pageId) override;

protected:
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    // How the team selection works, shown under the tactic choice.
    static QString algorithmHint();
    void rebuild();
    // Manual bridges (two-phase tactics): uid -> (slot with ball, slot
    // without ball), stored per tactic in the database settings; the
    // starting XI and the B-team each have their own set.
    using Bridges = QHash<QString, QPair<QString, QString>>;
    Bridges loadBridges(const QString &tactic, bool bTeam = false) const;
    void saveBridges(const QString &tactic, const Bridges &bridges, bool bTeam = false);
    // Right-click on a card of the starting XI or B-team: the usual menu plus
    // "move to slot" entries with the value each move costs.
    // phases: which line-ups get a "move" submenu (1 = with ball, 2 = without,
    // 3 = both, from the combined view).
    void showBridgeMenu(const QString &uid, const QPoint &globalPos, int phases);
    // A player of the current two-phase starting XI or B-team (bridge menu).
    bool hasBridgeMenu(const QString &uid) const;
    // Shows the pitches of the chosen view (two-phase tactics).
    void applyPhaseView();
    void updatePitchLayout();
    // Who replaces the long-term injured: slot by slot, all fit vs without them.
    void fillInjuryBox(const std::vector<const Player *> &injured,
                       const SquadResult &allFit, const SquadResult &withoutInjured,
                       const QStringList &slotOrder, const QHash<QString, QString> &positions);
    void fillSurplusTable(QTableWidget *table, const std::vector<const Player *> &players,
                          bool includeTalent);
    void fillDepthTable(const QHash<QString, QList<DepthOption>> &options);

    // --- Bridge search and squad depth per missing starter (BestXiDepth.cpp) ---
    // What a pitch shows, so a right-click can hand its place over to the
    // scouting search. partner: the other line-up of the same team (FM27).
    struct PitchTeam {
        QHash<QString, XiCell> cells;    // slot -> player
        QHash<QString, QString> lineUp;  // slot -> role
        QStringList order;               // slots in pitch order
        TacticPitchWidget *partner = nullptr;
        bool ip = false;                 // the line-up with ball
    };
    void clearPitchTeams();
    // "Search in scouting" entries for a place of a pitch (filled or empty).
    void addScoutActions(QMenu &menu, TacticPitchWidget *pitch, const QString &slot);
    void showEmptySlotMenu(TacticPitchWidget *pitch, const QString &slot, const QPoint &globalPos);
    // One row per starter: the extra player who covers his absence and who moves.
    void fillOutageTable(const QList<OutageCover> &covers, bool twoPhase);

    ThemeManager &m_theme;
    QScrollArea *m_scroll = nullptr;
    QWidget *m_viewControls = nullptr;
    QHBoxLayout *m_combinedLayout = nullptr;
    bool m_twoPhase = false;

    QLabel *m_heading = nullptr;
    QComboBox *m_tacticCombo = nullptr;
    QLabel *m_competitionLabel = nullptr;
    QComboBox *m_competitionCombo = nullptr; // only with registration rules
    QLabel *m_registrationNote = nullptr;    // who is left out, or why nobody is
    QLabel *m_hint = nullptr;         // algorithm explanation, shown on demand
    QToolButton *m_hintToggle = nullptr;
    QLabel *m_clubNotice = nullptr;   // "choose your club first"
    QGroupBox *m_injuryBox = nullptr; // only while someone is marked injured
    QLabel *m_injuryNote = nullptr;   // names (clickable) + what it costs
    QCheckBox *m_planInjuredCheck = nullptr;
    QTableWidget *m_injuryTable = nullptr;
    QTabWidget *m_tabs = nullptr;

    QLabel *m_xiTitle = nullptr;
    QLabel *m_bTitle = nullptr;
    TacticPitchWidget *m_xiPitch = nullptr;    // two-phase tactics: out of possession
    TacticPitchWidget *m_bTeamPitch = nullptr;
    QPushButton *m_xiButton = nullptr;         // Startelf / B-Team switch
    QPushButton *m_bButton = nullptr;
    QStackedWidget *m_teamStack = nullptr;     // 0/1: FM27 XI/B-team, 2: FM24, 3: combined teams
    QWidget *m_teamSwitch = nullptr;           // the switch (two-phase tactics only)
    TacticPitchWidget *m_singleXiPitch = nullptr; // FM24: starting XI ...
    TacticPitchWidget *m_singleBPitch = nullptr;  // ... and B-team side by side
    // Tactical view of a two-phase tactic: combined (one pitch, each player
    // between his two places), with ball, without ball, or both side by side.
    enum PhaseView { Combined = 0, InPossession = 1, OutOfPossession = 2, BothPhases = 3 };
    QWidget *m_phaseSwitch = nullptr;
    int m_phaseView = Combined;
    struct TeamPage {
        QWidget *ipColumn = nullptr;
        QWidget *oopColumn = nullptr;
        QWidget *combinedColumn = nullptr;
        TacticPitchWidget *combined = nullptr;
    } m_teamPages[3];
    QLabel *m_xiIpTitle = nullptr;
    QLabel *m_bIpTitle = nullptr;
    QLabel *m_phaseNote = nullptr;
    QToolButton *m_lineUpSettingsButton = nullptr; // opens Settings -> Squad and analysis
    QWidget *m_bridgeBar = nullptr;            // "manually adjusted: -x" + reset
    QLabel *m_bridgeNote = nullptr;
    // State of the last two-phase calculation, for the bridge menu.
    struct BridgeState {
        QString tactic;
        std::vector<const Player *> pool;
        double share = 0.5;
        XiLimit xiLimit;
        Bridges bridges;          // applied (only players still in the pool)
        Bridges bTeamBridges;     // the same for the B-team
        Bridges slotsOfUid;       // current starting XI and B-team
        QSet<QString> bTeamUids;  // who of them plays in the B-team
        double current = 0.0;     // value of the starting XI shown
        double optimum = 0.0;     // value without manual bridges
        double bCurrent = 0.0;    // the same for the B-team
        double bOptimum = 0.0;
    } m_bridge;
    TacticPitchWidget *m_xiIpPitch = nullptr;  // in possession
    TacticPitchWidget *m_bTeamIpPitch = nullptr;
    QHash<TacticPitchWidget *, PitchTeam> m_pitchTeams;
    QString m_pitchTactic;
    QHash<QString, double> m_valueOfUid; // starting XI value per player (reference)
    QGroupBox *m_outageBox = nullptr;
    QLabel *m_outageNote = nullptr;
    QTableWidget *m_outageTable = nullptr;
    QGroupBox *m_depthBox = nullptr;
    // [0] = with ball (or the only table), [1] = without ball, side by side.
    QTableWidget *m_depthTables[2] = {nullptr, nullptr};
    QLabel *m_depthCaptions[2] = {nullptr, nullptr};
    QLabel *m_depthEmpty = nullptr;

    QLabel *m_secondXiTitle = nullptr;
    TacticPitchWidget *m_secondXiPitch = nullptr;
    TacticPitchWidget *m_youthXiPitch = nullptr;
    QGroupBox *m_loanBox = nullptr;
    QTableWidget *m_loanTable = nullptr;
    QGroupBox *m_sellBox = nullptr;
    QTableWidget *m_sellTable = nullptr;

    SigningAdvisorTab *m_signingTab = nullptr;

    bool m_updating = false;
};

} // namespace fm
