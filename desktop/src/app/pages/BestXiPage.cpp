#include "BestXiPage.h"
#include "core/DwrsDisplay.h"

#include "../AppContext.h"
#include "../PlayerActions.h"
#include "../theming/ThemeManager.h"
#include "../widgets/NumericTableItem.h"
#include "../widgets/TacticPitchWidget.h"
#include "PageHelpers.h"
#include "SigningAdvisorTab.h"
#include "core/Registration.h"
#include "core/SideSwitch.h"
#include "core/SquadBuilder.h"
#include "core/TalentEngine.h"
#include "core/Utils.h"
#include "core/GameTerms.h"

#include <QCheckBox>
#include <QFrame>
#include <QPushButton>
#include <QStackedWidget>
#include <QButtonGroup>
#include <QComboBox>
#include <QCursor>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLocale>
#include <QMenu>
#include <QLabel>
#include <QScrollArea>
#include <QScrollBar>
#include <QEvent>
#include <QTabBar>
#include <QTabWidget>
#include <QTableWidget>
#include <QToolButton>
#include <QVBoxLayout>

#include <algorithm>

namespace fm {

namespace {

// Value behind each competition combo entry. An empty combo (no registration
// rules active) reads as 0: no competition, hence no restriction.
constexpr int kLeague = 1; // restricted only if the league has a squad list
constexpr int kUefa = 2;   // list A + B
constexpr int kCup = 3;    // domestic cups: no registration

} // namespace

BestXiPage::BestXiPage(AppContext &context, ThemeManager &theme, QWidget *parent)
    : PageBase(context, parent)
    , m_theme(theme)
{
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    auto *scroll = new QScrollArea(this);
    m_scroll = scroll;
    scroll->viewport()->installEventFilter(this);
    scroll->verticalScrollBar()->setSingleStep(16);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    outer->addWidget(scroll);
    auto *content = new QWidget;
    auto *layout = new QVBoxLayout(content);
    layout->setContentsMargins(18, 14, 18, 14);
    layout->setSpacing(10);
    scroll->setWidget(content);

    m_heading = new QLabel(tr("Best XI"), content);
    m_heading->setObjectName(QStringLiteral("pageTitle"));
    layout->addWidget(m_heading);

    auto *tacticRow = new QHBoxLayout;
    tacticRow->addWidget(new QLabel(tr("Tactic:"), content));
    m_tacticCombo = new QComboBox(content);
    m_tacticCombo->setMinimumWidth(260);
    tacticRow->addWidget(m_tacticCombo);
    // The bundled tactics are examples; your own go into the tactic editor.
    auto *ownTactic = new QPushButton(tr("＋ Own tactic"), content);
    ownTactic->setCursor(Qt::PointingHandCursor);
    ownTactic->setToolTip(tr("The bundled tactics are only examples. Create your own in the "
                             "tactic editor; updates leave them untouched."));
    connect(ownTactic, &QPushButton::clicked, this,
            [this] { m_context.requestNavigation(QStringLiteral("new_tactic")); });
    tacticRow->addWidget(ownTactic);
    m_competitionLabel = new QLabel(tr("Competition:"), content);
    tacticRow->addSpacing(16);
    tacticRow->addWidget(m_competitionLabel);
    m_competitionCombo = new QComboBox(content);
    m_competitionCombo->setMinimumWidth(260);
    m_competitionCombo->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    m_competitionCombo->setToolTip(
        tr("Limits the first team to the players eligible in the competition: the saved squad "
           "list (Squad → Squad Registration) plus everyone who may play without a slot. In "
           "the cup everyone may play."));
    tacticRow->addWidget(m_competitionCombo);
    tacticRow->addStretch(1);
    // How the line-up is computed: one click away instead of always on screen.
    m_hintToggle = new QToolButton(content);
    m_hintToggle->setText(tr("Provably optimal"));
    m_hintToggle->setToolTip(tr("Show or hide how the line-up is computed"));
    m_hintToggle->setCheckable(true);
    m_hintToggle->setArrowType(Qt::RightArrow);
    m_hintToggle->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    tacticRow->addWidget(m_hintToggle);
    layout->addLayout(tacticRow);

    m_clubNotice = new QLabel(tr("Please choose your club first (Overview or Settings)."),
                              content);
    m_clubNotice->setWordWrap(true);
    m_clubNotice->setVisible(false);
    layout->addWidget(m_clubNotice);

    m_registrationNote = new QLabel(content);
    m_registrationNote->setWordWrap(true);
    layout->addWidget(m_registrationNote);

    m_hint = new QLabel(algorithmHint(), content);
    m_hint->setWordWrap(true);
    m_hint->setObjectName(QStringLiteral("kpiCaption"));
    m_hint->setVisible(false);
    layout->addWidget(m_hint);
    connect(m_hintToggle, &QToolButton::toggled, this, [this](bool shown) {
        m_hint->setVisible(shown);
        m_hintToggle->setArrowType(shown ? Qt::DownArrow : Qt::RightArrow);
    });

    // Long-term injuries: who is missing and who takes over.
    m_injuryBox = new QGroupBox(content);
    m_injuryBox->setVisible(false);
    {
        auto *injuryLayout = new QVBoxLayout(m_injuryBox);
        auto *noteRow = new QHBoxLayout;
        m_injuryNote = new QLabel(m_injuryBox);
        m_injuryNote->setWordWrap(true);
        m_injuryNote->setTextFormat(Qt::RichText);
        m_injuryNote->setToolTip(tr("Click a name to open the player menu (e.g. to "
                                    "mark him fit again)."));
        noteRow->addWidget(m_injuryNote, 1);
        m_planInjuredCheck = new QCheckBox(tr("Plan them in anyway"), m_injuryBox);
        m_planInjuredCheck->setToolTip(
            tr("Shows the line-up as if everyone were fit. The table keeps comparing all "
               "fit against without the injured."));
        noteRow->addWidget(m_planInjuredCheck, 0, Qt::AlignTop);
        injuryLayout->addLayout(noteRow);
        m_injuryTable = new QTableWidget(m_injuryBox);
        m_injuryTable->setColumnCount(8);
        m_injuryTable->setHorizontalHeaderLabels({tr("Team"), tr("Slot"), tr("Role"),
                                                  tr("All fit"), tr("DWRS"),
                                                  tr("Without injured"), tr("DWRS"), tr("Δ")});
        m_injuryTable->verticalHeader()->setVisible(false);
        m_injuryTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        m_injuryTable->setAlternatingRowColors(true);
        m_injuryTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        // Columns follow their content even when the page is polished later.
        m_injuryTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
        m_injuryTable->horizontalHeader()->setStretchLastSection(true);
        m_injuryTable->setWordWrap(false);
        m_injuryTable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        injuryLayout->addWidget(m_injuryTable);
    }
    layout->addWidget(m_injuryBox);
    connect(m_planInjuredCheck, &QCheckBox::toggled, this, [this] {
        if (!m_updating)
            rebuild();
    });
    connect(m_injuryNote, &QLabel::linkActivated, this, [this](const QString &uid) {
        PlayerActions::showContextMenu(m_context, this, uid, QCursor::pos());
    });
    // Both player columns carry their own uid.
    PlayerActions::attachToTableWidget(m_context, m_injuryTable, -1);

    m_tabs = new QTabWidget(content);
    // Hidden pages (especially the signing form) must not force the pitch
    // page wider than its viewport.
    m_tabs->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);

    // --- Tab 1: first team ---
    {
        auto *tab = new QWidget;
        auto *tabLayout = new QVBoxLayout(tab);
        // Starting XI / B-team: one click apart, both line-ups (FM27: with
        // ball left, without ball right, like the game) side by side.
        m_viewControls = new QWidget(this);
        auto *switchRow = new QHBoxLayout(m_viewControls);
        switchRow->setContentsMargins(18, 6, 18, 6);
        outer->insertWidget(0, m_viewControls);
        auto *segmented = new QFrame(tab);
        m_teamSwitch = segmented;
        segmented->setObjectName(QStringLiteral("segmented"));
        auto *segLayout = new QHBoxLayout(segmented);
        segLayout->setContentsMargins(3, 3, 3, 3);
        segLayout->setSpacing(3);
        m_xiButton = new QPushButton(tr("Starting XI"), segmented);
        m_bButton = new QPushButton(tr("B-Team"), segmented);
        auto *teamGroup = new QButtonGroup(tab);
        for (QPushButton *button : {m_xiButton, m_bButton}) {
            button->setCheckable(true);
            button->setObjectName(QStringLiteral("segmentButton"));
            button->setCursor(Qt::PointingHandCursor);
            button->setFocusPolicy(Qt::StrongFocus);
            button->setMinimumWidth(110);
            teamGroup->addButton(button);
            segLayout->addWidget(button);
        }
        m_xiButton->setChecked(true);
        switchRow->addWidget(segmented);
        switchRow->addSpacing(16);
        // The view of a two-phase tactic, apart from the team choice.
        auto *phases = new QFrame(tab);
        m_phaseSwitch = phases;
        phases->setObjectName(QStringLiteral("segmented"));
        auto *phaseLayout = new QHBoxLayout(phases);
        phaseLayout->setContentsMargins(3, 3, 3, 3);
        phaseLayout->setSpacing(3);
        auto *phaseGroup = new QButtonGroup(tab);
        const QList<QPair<int, QString>> views = {
            {Combined, tr("Combined")},
            {InPossession, tr("In possession")},
            {OutOfPossession, tr("Out of possession")},
            {BothPhases, tr("Both")}};
        for (const auto &[view, text] : views) {
            auto *button = new QPushButton(text, phases);
            button->setCheckable(true);
            button->setObjectName(QStringLiteral("segmentButton"));
            button->setCursor(Qt::PointingHandCursor);
            button->setChecked(view == m_phaseView);
            phaseGroup->addButton(button, view);
            phaseLayout->addWidget(button);
        }
        phases->setToolTip(
            tr("Combined: Starting XI and B-team side by side, with the selected team on the "
               "left. On narrow screens only the selected team is shown. Each player sits "
               "between his two positions. Both: in and out of possession for the selected team."));
        connect(phaseGroup, &QButtonGroup::idClicked, this, [this](int view) {
            m_phaseView = view;
            applyPhaseView();
        });
        switchRow->addWidget(phases);
        switchRow->addStretch(1);

        m_phaseNote = new QLabel(tab);
        m_phaseNote->setWordWrap(true);
        m_phaseNote->setObjectName(QStringLiteral("kpiCaption"));
        m_phaseNote->setVisible(false);
        tabLayout->addWidget(m_phaseNote);
        m_lineUpSettingsButton = new QToolButton(tab);
        m_lineUpSettingsButton->setText(tr("Line-up settings →"));
        m_lineUpSettingsButton->setObjectName(QStringLiteral("foldButton"));
        m_lineUpSettingsButton->setCursor(Qt::PointingHandCursor);
        m_lineUpSettingsButton->setToolTip(tr("Side switches, specialist allowance and position "
                                              "familiarity (Settings → Squad and analysis)"));
        m_lineUpSettingsButton->setVisible(false);
        connect(m_lineUpSettingsButton, &QToolButton::clicked, this,
                [this] { m_context.requestNavigation(QStringLiteral("settings_squad_analysis")); });
        tabLayout->addWidget(m_lineUpSettingsButton, 0, Qt::AlignLeft);

        m_bridgeBar = new QFrame(tab);
        m_bridgeBar->setObjectName(QStringLiteral("bridgeBar"));
        auto *bridgeLayout = new QHBoxLayout(m_bridgeBar);
        bridgeLayout->setContentsMargins(0, 0, 0, 0);
        m_bridgeNote = new QLabel(m_bridgeBar);
        m_bridgeNote->setWordWrap(true);
        auto *bridgeReset = new QPushButton(tr("Restore suggestion"), m_bridgeBar);
        bridgeReset->setCursor(Qt::PointingHandCursor);
        connect(bridgeReset, &QPushButton::clicked, this, [this] {
            saveBridges(m_bridge.tactic, {});
            saveBridges(m_bridge.tactic, {}, true);
            rebuild();
        });
        bridgeLayout->addWidget(m_bridgeNote, 1);
        bridgeLayout->addWidget(bridgeReset);
        m_bridgeBar->setVisible(false);
        tabLayout->addWidget(m_bridgeBar);

        m_teamStack = new QStackedWidget(tab);
        const auto makePage = [this](TacticPitchWidget *&ipPitch, TacticPitchWidget *&oopPitch,
                                     QLabel *&ipTitle, QLabel *&oopTitle, TeamPage &team) {
            auto *page = new QWidget;
            auto *row = new QHBoxLayout(page);
            row->setContentsMargins(0, 0, 0, 0);
            const auto column = [&](QLabel *&title, TacticPitchWidget *&pitch,
                                    const QString &text) {
                auto *widget = new QWidget(page);
                auto *layout = new QVBoxLayout(widget);
                layout->setContentsMargins(0, 0, 0, 0);
                title = new QLabel(text, widget);
                title->setObjectName(QStringLiteral("sectionTitle"));
                title->setAlignment(Qt::AlignHCenter);
                pitch = new TacticPitchWidget(m_theme, widget);
                layout->addWidget(title);
                layout->addWidget(pitch, 0, Qt::AlignTop | Qt::AlignHCenter);
                row->addWidget(widget, 1);
                return widget;
            };
            team.ipColumn = column(ipTitle, ipPitch, tr("In possession"));
            team.oopColumn = column(oopTitle, oopPitch, tr("Out of possession"));
            QLabel *combinedTitle = nullptr;
            team.combinedColumn = column(combinedTitle, team.combined, tr("Combined"));
            team.combinedColumn->setVisible(false);
            return page;
        };
        m_teamStack->addWidget(
            makePage(m_xiIpPitch, m_xiPitch, m_xiIpTitle, m_xiTitle, m_teamPages[0]));
        m_teamStack->addWidget(
            makePage(m_bTeamIpPitch, m_bTeamPitch, m_bIpTitle, m_bTitle, m_teamPages[1]));
        m_teamPages[0].combinedColumn->findChild<QLabel *>()->setText(tr("Starting XI · Combined"));
        m_teamPages[1].combinedColumn->findChild<QLabel *>()->setText(tr("B-Team · Combined"));
        // FM24 (one line-up): starting XI and B-team side by side, as in 1.6.2.
        {
            QLabel *xiTitle = nullptr;
            QLabel *bTitle = nullptr;
            m_teamStack->addWidget(
                makePage(m_singleXiPitch, m_singleBPitch, xiTitle, bTitle, m_teamPages[2]));
            xiTitle->setText(tr("Starting XI"));
            bTitle->setText(tr("B-Team"));
        }
        tabLayout->addWidget(m_teamStack);
        auto *combinedPage = new QWidget;
        m_combinedLayout = new QHBoxLayout(combinedPage);
        m_combinedLayout->setContentsMargins(0, 0, 0, 0);
        m_combinedLayout->addWidget(m_teamPages[0].combinedColumn, 1);
        m_combinedLayout->addWidget(m_teamPages[1].combinedColumn, 1);
        m_teamStack->addWidget(combinedPage);
        connect(m_xiButton, &QPushButton::toggled, this, [this] { applyPhaseView(); });

        m_outageBox = new QGroupBox(tr("Squad depth: a starter is missing"), tab);
        auto *outageLayout = new QVBoxLayout(m_outageBox);
        m_outageNote = new QLabel(m_outageBox);
        m_outageNote->setWordWrap(true);
        m_outageNote->setObjectName(QStringLiteral("kpiCaption"));
        outageLayout->addWidget(m_outageNote);
        m_outageTable = new QTableWidget(m_outageBox);
        m_outageTable->setColumnCount(8);
        m_outageTable->setHorizontalHeaderLabels({tr("Unavailable"), tr("Places"), tr("Comes on"),
                                                  tr("Plays at"), tr("DWRS"),
                                                  tr("XI change"), tr("Who covers"),
                                                  tr("Other moves")});
        m_outageTable->horizontalHeaderItem(6)->setToolTip(
            tr("Who fills the vacated places: the incoming player or a teammate who moves "
               "across for it."));
        m_outageTable->horizontalHeaderItem(5)->setToolTip(
            tr("How the value of the whole starting XI (sum of DWRS) changes compared with the "
               "XI shown."));
        m_outageTable->verticalHeader()->setVisible(false);
        m_outageTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        m_outageTable->setAlternatingRowColors(true);
        m_outageTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        m_outageTable->setWordWrap(true);
        m_outageTable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_outageTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        outageLayout->addWidget(m_outageTable);
        m_outageBox->setVisible(false);
        tabLayout->addWidget(m_outageBox);

        m_depthBox = new QGroupBox(tr("Reserve options per role"), tab);
        auto *depthLayout = new QVBoxLayout(m_depthBox);
        m_depthEmpty = new QLabel(m_depthBox);
        m_depthEmpty->setWordWrap(true);
        m_depthEmpty->setObjectName(QStringLiteral("kpiCaption"));
        depthLayout->addWidget(m_depthEmpty);
        // Two tables side by side (with / without ball) when the version
        // has role phases; otherwise only the first one is used.
        auto *depthRow = new QHBoxLayout;
        depthRow->setSpacing(24);
        for (int i = 0; i < 2; ++i) {
            auto *column = new QVBoxLayout;
            m_depthCaptions[i] = new QLabel(i == 0 ? tr("In possession (IP)") : tr("Out of possession (OOP)"),
                                            m_depthBox);
            m_depthCaptions[i]->setObjectName(QStringLiteral("sectionTitle"));
            column->addWidget(m_depthCaptions[i]);
            auto *table = new QTableWidget(m_depthBox);
            table->setColumnCount(5);
            table->setHorizontalHeaderLabels(
                {tr("Role"), tr("Name"), tr("Age"), tr("DWRS"), tr("Suitability")});
            table->verticalHeader()->setVisible(false);
            table->setEditTriggers(QAbstractItemView::NoEditTriggers);
            table->setAlternatingRowColors(true);
            table->setSortingEnabled(true);
            table->setSelectionBehavior(QAbstractItemView::SelectRows);
            table->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            column->addWidget(table);
            column->addStretch(1);
            depthRow->addLayout(column);
            m_depthTables[i] = table;
        }
        depthRow->addStretch(1);
        depthLayout->addLayout(depthRow);
        tabLayout->addWidget(m_depthBox);
        tabLayout->addStretch(1);
        m_tabs->addTab(tab, tr("First Team"));
    }

    // --- Tab 2: youth & second team ---
    {
        auto *tab = new QWidget;
        auto *tabLayout = new QVBoxLayout(tab);
        auto *pitchRow = new QHBoxLayout;
        auto *secondColumn = new QVBoxLayout;
        m_secondXiTitle = new QLabel(tr("Second Team XI"), tab);
        m_secondXiTitle->setObjectName(QStringLiteral("sectionTitle"));
        m_secondXiTitle->setAlignment(Qt::AlignHCenter);
        m_secondXiPitch = new TacticPitchWidget(m_theme, tab);
        secondColumn->addWidget(m_secondXiTitle);
        secondColumn->addWidget(m_secondXiPitch, 0, Qt::AlignTop | Qt::AlignHCenter);
        auto *youthColumn = new QVBoxLayout;
        auto *youthTitle = new QLabel(tr("Youth XI"), tab);
        youthTitle->setObjectName(QStringLiteral("sectionTitle"));
        youthTitle->setAlignment(Qt::AlignHCenter);
        m_youthXiPitch = new TacticPitchWidget(m_theme, tab);
        youthColumn->addWidget(youthTitle);
        youthColumn->addWidget(m_youthXiPitch, 0, Qt::AlignTop | Qt::AlignHCenter);
        pitchRow->addLayout(secondColumn, 1);
        pitchRow->addLayout(youthColumn, 1);
        tabLayout->addLayout(pitchRow);

        auto *manageHint = new QLabel(
            tr("Manage these players under Transfers → Loans & Sales."), tab);
        tabLayout->addWidget(manageHint);

        const auto makeTable = [tab](const QStringList &headers) {
            auto *table = new QTableWidget(tab);
            table->setColumnCount(headers.size());
            table->setHorizontalHeaderLabels(headers);
            table->verticalHeader()->setVisible(false);
            table->setEditTriggers(QAbstractItemView::NoEditTriggers);
            table->setAlternatingRowColors(true);
            table->setSortingEnabled(true);
            table->setMinimumHeight(240);
            table->horizontalHeader()->setStretchLastSection(true);
            return table;
        };
        m_loanBox = new QGroupBox(tr("Promising talents to loan out (by "
                                     "talent score)"),
                                  tab);
        auto *loanLayout = new QVBoxLayout(m_loanBox);
        m_loanTable = makeTable({tr("Name"), tr("Age"), tr("Position"), tr("Best Role"),
                                 tr("Best DWRS"), tr("Talent"), tr("Det"), tr("Wor"),
                                 tr("Transfer"), tr("Loan")});
        loanLayout->addWidget(m_loanTable);
        tabLayout->addWidget(m_loanBox);

        m_sellBox = new QGroupBox(tr("Surplus players for sale / release"), tab);
        auto *sellLayout = new QVBoxLayout(m_sellBox);
        m_sellTable = makeTable({tr("Name"), tr("Age"), tr("Position"), tr("Best Role"),
                                 tr("Best DWRS"), tr("Det"), tr("Wor"), tr("Transfer"),
                                 tr("Loan")});
        sellLayout->addWidget(m_sellTable);
        tabLayout->addWidget(m_sellBox);
        tabLayout->addStretch(1);

        m_tabs->addTab(tab, tr("Youth && Second Team"));
    }

    // --- Tab 3: where buying really improves the line-up ---
    m_signingTab = new SigningAdvisorTab(m_context);
    m_tabs->addTab(m_signingTab, tr("Signing Advisor"));

    // The main window's tabs choose the view (showSection).
    m_tabs->tabBar()->hide();
    layout->addWidget(m_tabs, 1);

    for (QComboBox *combo : {m_tacticCombo, m_competitionCombo}) {
        connect(combo, &QComboBox::currentIndexChanged, this, [this] {
            if (!m_updating)
                rebuild();
        });
    }

    // Combined pitches: actions that need a phase go through that phase's
    // pitch (bridge menu with both phases, scouting from the place with ball).
    for (int t = 0; t < 2; ++t) {
        TacticPitchWidget *combined = m_teamPages[t].combined;
        const bool startingXi = t == 0;
        connect(combined, &TacticPitchWidget::playerDoubleClicked, this,
                [this](const QString &uid) { PlayerActions::openProfile(m_context, uid); });
        connect(combined, &TacticPitchWidget::playerContextMenuRequested, this,
                [this, startingXi](const QString &uid, const QPoint &globalPos) {
                    if (hasBridgeMenu(uid)) {
                        showBridgeMenu(uid, globalPos, 3);
                        return;
                    }
                    TacticPitchWidget *ipPitch = startingXi ? m_xiIpPitch : m_bTeamIpPitch;
                    QString slot;
                    const PitchTeam team = m_pitchTeams.value(ipPitch);
                    for (auto it = team.cells.cbegin(); it != team.cells.cend(); ++it) {
                        if (it->playerUid == uid)
                            slot = it.key();
                    }
                    PlayerActions::showContextMenu(
                        m_context, this, uid, globalPos, [this, ipPitch, slot](QMenu &menu) {
                            if (!slot.isEmpty())
                                addScoutActions(menu, ipPitch, slot);
                        });
                });
        connect(combined, &TacticPitchWidget::emptySlotContextMenuRequested, this,
                [this, startingXi](const QString &key, const QPoint &globalPos) {
                    const bool ip = key.startsWith(QLatin1String("ip:"));
                    const QString slot = key.section(QLatin1Char(':'), 1);
                    TacticPitchWidget *pitch = startingXi ? (ip ? m_xiIpPitch : m_xiPitch)
                                                          : (ip ? m_bTeamIpPitch : m_bTeamPitch);
                    showEmptySlotMenu(pitch, slot, globalPos);
                });
    }

    // Player boxes on the pitches are interactive (M13).
    for (TacticPitchWidget *pitch : {m_xiPitch, m_bTeamPitch, m_xiIpPitch, m_bTeamIpPitch,
                                     m_singleXiPitch, m_singleBPitch, m_secondXiPitch,
                                     m_youthXiPitch}) {
        connect(pitch, &TacticPitchWidget::playerDoubleClicked, this,
                [this](const QString &uid) { PlayerActions::openProfile(m_context, uid); });
        connect(pitch, &TacticPitchWidget::playerContextMenuRequested, this,
                [this, pitch](const QString &uid, const QPoint &globalPos) {
                    // Starting XI and B-team of a two-phase tactic: bridges can be moved.
                    const bool twoPhasePitch = pitch == m_xiPitch || pitch == m_xiIpPitch
                                               || pitch == m_bTeamPitch || pitch == m_bTeamIpPitch;
                    if (twoPhasePitch && hasBridgeMenu(uid)) {
                        const bool ip = pitch == m_xiIpPitch || pitch == m_bTeamIpPitch;
                        showBridgeMenu(uid, globalPos, ip ? 1 : 2);
                        return;
                    }
                    QString slot;
                    const PitchTeam team = m_pitchTeams.value(pitch);
                    for (auto it = team.cells.cbegin(); it != team.cells.cend(); ++it) {
                        if (it->playerUid == uid)
                            slot = it.key();
                    }
                    PlayerActions::showContextMenu(
                        m_context, this, uid, globalPos, [this, pitch, slot](QMenu &menu) {
                            if (!slot.isEmpty())
                                addScoutActions(menu, pitch, slot);
                        });
                });
        connect(pitch, &TacticPitchWidget::emptySlotContextMenuRequested, this,
                [this, pitch](const QString &slot, const QPoint &globalPos) {
                    showEmptySlotMenu(pitch, slot, globalPos);
                });
    }
    PlayerActions::attachToTableWidget(m_context, m_loanTable);
    PlayerActions::attachToTableWidget(m_context, m_sellTable);
    // The depth options carry a player uid in column 1 (Name).
    PlayerActions::attachToTableWidget(m_context, m_depthTables[0], 1);
    PlayerActions::attachToTableWidget(m_context, m_depthTables[1], 1);
}

void BestXiPage::showSection(const QString &pageId)
{
    const bool signing = pageId == QLatin1String("signing_advisor");
    m_tabs->setCurrentIndex(signing ? 2 : pageId == QLatin1String("best_xi_youth") ? 1 : 0);
    m_viewControls->setVisible(m_twoPhase && m_tabs->currentIndex() == 0);
    m_heading->setText(signing ? tr("Signing Advisor") : tr("Best XI"));
}

void BestXiPage::releaseStoreRows()
{
    m_signingTab->clear();
    m_bridge = BridgeState(); // its pool points into the store
    clearPitchTeams();
}

QString BestXiPage::algorithmHint()
{
    return tr("Starting XI and B-team are computed together as an assignment problem with the "
              "Hungarian algorithm (Kuhn–Munkres): players are assigned to positions one to one so "
              "that the sum of the ratings is maximal. No other line-up has a stronger starting "
              "XI, and of all equally strong ones you get the strongest B-team — versatile players "
              "play where their absence costs least. Based on the DWRS per role, weighted by "
              "playing time and natural position; primary roles are respected.");
}

void BestXiPage::refresh()
{
    m_updating = true;
    const QString previous = m_tacticCombo->currentText();
    m_tacticCombo->clear();
    m_tacticCombo->addItems(favoritesFirstTactics(m_context, false));
    if (!previous.isEmpty() && m_tacticCombo->findText(previous) >= 0)
        m_tacticCombo->setCurrentText(previous);

    // Competition choice — league, UEFA competitions, domestic cup. Each has
    // its own eligibility: the league and UEFA lists are independent of each
    // other, the cups need no registration at all.
    const Registration::Settings registration = m_context.registrationSettings();
    const QVariant previousCompetition = m_competitionCombo->currentData();
    m_competitionCombo->clear();
    if (registration.active()) {
        const QString league = Registration::leagueDisplayName(registration.league);
        const QString cup = Registration::cupDisplayName(registration.league);
        if (Registration::restrictsSquad(registration.league))
            m_competitionCombo->addItem(tr("%1 (squad list)").arg(league), kLeague);
        else
            m_competitionCombo->addItem(
                tr("%1 (all players)").arg(league.isEmpty() ? tr("League") : league), kLeague);
        if (registration.uefa)
            m_competitionCombo->addItem(
                tr("Champions / Europa / Conference League (list A + B)"), kUefa);
        m_competitionCombo->addItem(
            tr("%1 (all players)").arg(cup.isEmpty() ? tr("Cup") : cup), kCup);
        if (previousCompetition.isValid())
            m_competitionCombo->setCurrentIndex(
                std::max(0, m_competitionCombo->findData(previousCompetition)));
    }
    m_competitionLabel->setVisible(registration.active());
    m_competitionCombo->setVisible(registration.active());
    m_updating = false;
    rebuild();
}

void BestXiPage::rebuild()
{
    const QString userClub = m_context.userClub();
    const QString secondClub = m_context.secondTeamClub();
    const QString tactic = m_tacticCombo->currentText();

    clearPitchTeams();
    if (userClub.isEmpty() || tactic.isEmpty()) {
        m_twoPhase = false;
        m_viewControls->hide();
        m_phaseNote->hide();
        m_lineUpSettingsButton->hide();
        m_bridgeBar->hide();
        m_outageBox->setVisible(false);
        m_clubNotice->setVisible(true);
        m_registrationNote->setVisible(false);
        m_xiPitch->clearData();
        m_bTeamPitch->clearData();
        m_singleXiPitch->clearData();
        m_singleBPitch->clearData();
        m_xiIpPitch->clearData();
        m_bTeamIpPitch->clearData();
        m_teamPages[0].combined->clearData();
        m_teamPages[1].combined->clearData();
        m_secondXiPitch->clearData();
        m_youthXiPitch->clearData();
        m_injuryBox->setVisible(false);
        m_signingTab->setSquad(QString(), {});
        return;
    }
    m_clubNotice->setVisible(false);

    const auto positions = m_context.definitions().tacticRoles().value(tactic);
    const QStringList slotOrder = m_context.definitions().tacticSlotOrder(tactic);
    const auto layout = m_context.definitions().tacticLayouts().value(tactic);
    const auto roleNames = m_context.definitions().roleDisplayMap();
    const RoleRatings &ratings = m_context.ratings();

    // Long-term injured players are left out of every squad unless the user
    // plans them in anyway.
    const bool planInjured = m_planInjuredCheck->isChecked();
    std::vector<const Player *> clubAll, secondAll, injured;
    for (const Player &player : m_context.store().players()) {
        const bool firstTeam = player.club == userClub;
        if (!firstTeam && (secondClub.isEmpty() || player.club != secondClub))
            continue;
        (firstTeam ? clubAll : secondAll).push_back(&player);
        if (player.longTermInjured)
            injured.push_back(&player);
    }
    const auto fitOnly = [](const std::vector<const Player *> &players) {
        std::vector<const Player *> fit;
        for (const Player *player : players) {
            if (!player->longTermInjured)
                fit.push_back(player);
        }
        return fit;
    };
    const std::vector<const Player *> clubFit = fitOnly(clubAll);
    const std::vector<const Player *> secondFit = fitOnly(secondAll);
    const std::vector<const Player *> &clubPlayers = planInjured ? clubAll : clubFit;
    const std::vector<const Player *> &secondPlayers = planInjured ? secondAll : secondFit;

    // Registration: with a competition chosen, the first team is built only
    // from the players who may play in it. Second-team players count when they
    // are on the list themselves — the assistant fills free places with them.
    // The development squads (second team, youth, loan/sell lists) are about
    // the whole club, so they always start from the unrestricted first team.
    const int competitionMode = m_competitionCombo->currentData().toInt();
    const bool leagueList =
        competitionMode == kLeague
        && Registration::restrictsSquad(m_context.registrationSettings().league);
    const bool listedCompetition = leagueList || competitionMode == kUefa;
    const Registration::Competition competition = competitionMode == kUefa
                                                      ? Registration::Competition::Uefa
                                                      : Registration::Competition::League;
    const Registration::Quota competitionQuota =
        Registration::quotaFor(competition, m_context.registrationSettings());
    std::vector<const Player *> registrationPool = clubAll;
    registrationPool.insert(registrationPool.end(), secondAll.begin(), secondAll.end());
    const bool restricted =
        listedCompetition && Registration::hasSavedList(registrationPool, competition);
    // League starting-XI cap on non-EU players (Swiss Super League: 5).
    XiLimit xiLimit;
    if (competitionMode == kLeague) {
        const int cap =
            Registration::nonEuStartingLimit(m_context.registrationSettings().league);
        if (cap > 0) {
            xiLimit.max = cap;
            for (const Player *player : registrationPool)
                if (player->registration.nonEu)
                    xiLimit.uids.insert(player->uid);
        }
    }

    // The first team of one pool; *full receives the unrestricted squad,
    // *note (optional) who the competition leaves out and *pool (optional) the
    // players the first team was chosen from.
    const auto firstTeamOf = [&](const std::vector<const Player *> &club,
                                 const std::vector<const Player *> &second, SquadResult *full,
                                 QString *note, std::vector<const Player *> *pool) {
        *full = m_context.squadBuilder().calculateSquadForTactic(club, tactic, ratings, true, {},
                                                                 xiLimit);
        if (!restricted) {
            // A league without a squad list: players marked "not registered"
            // (Kader context menu) may still not play in it.
            if (competitionMode != kUefa && competitionMode != kCup && !leagueList) {
                std::vector<const Player *> registered;
                QStringList unregistered;
                for (const Player *player : club) {
                    if (player->registration.leagueBlocked)
                        unregistered << player->name;
                    else
                        registered.push_back(player);
                }
                if (!unregistered.isEmpty()) {
                    if (note)
                        *note = tr("Not registered, left out: %1")
                                    .arg(unregistered.join(QStringLiteral(", ")));
                    if (pool)
                        *pool = registered;
                    return m_context.squadBuilder().calculateSquadForTactic(
                        registered, tactic, ratings, true, {}, xiLimit);
                }
            }
            if (pool)
                *pool = club;
            return *full;
        }
        // Who the list costs: the players a free choice would line up.
        QSet<QString> unrestrictedTeams;
        for (const auto &team : {full->startingXi, full->bTeam})
            for (const XiCell &cell : team)
                if (cell.isFilled())
                    unrestrictedTeams.insert(cell.playerUid);
        std::vector<const Player *> eligiblePlayers;
        int leftOut = 0;
        QStringList missed;
        for (const auto *pool : {&club, &second}) {
            for (const Player *player : *pool) {
                const bool firstTeam = pool == &club;
                if (firstTeam ? Registration::isEligible(*player, competition, competitionQuota)
                              : Registration::isListed(*player, competition)) {
                    eligiblePlayers.push_back(player);
                } else if (firstTeam) {
                    ++leftOut;
                    if (unrestrictedTeams.contains(player->uid))
                        missed << player->name;
                }
            }
        }
        if (note) {
            if (leftOut == 0) {
                *note = tr("All first-team players are eligible.");
            } else {
                *note = tr("%1 first-team players are not registered and are left out.")
                            .arg(leftOut);
                if (!missed.isEmpty())
                    *note += QLatin1Char(' ')
                             + tr("Without the squad list these would be in the starting XI or B-team: %1")
                                   .arg(missed.join(QStringLiteral(", ")));
            }
        }
        SquadResult first = m_context.squadBuilder().calculateSquadForTactic(
            eligiblePlayers, tactic, ratings, true, {}, xiLimit);
        if (pool)
            *pool = std::move(eligiblePlayers);
        return first;
    };

    QString note;
    if (listedCompetition && !restricted)
        note = tr("No squad list saved for this competition yet — Best XI uses all "
                  "players. Save it under Squad → Squad Registration.");
    SquadResult full;
    std::vector<const Player *> firstPool;
    const SquadResult first =
        firstTeamOf(clubPlayers, secondPlayers, &full, &note, &firstPool);
    if (xiLimit.max > 0) {
        const QString capNote =
            tr("At most %1 non-EU players in the starting XI (marked: %2).")
                .arg(xiLimit.max)
                .arg(xiLimit.uids.size());
        note = note.isEmpty() ? capNote : note + QLatin1Char(' ') + capNote;
    }
    // Warns when the starting XI on the pitch breaks the cap anyway (the
    // optimisation keeps it, so this guards against anything forced).
    const auto showNote = [this, &note, &xiLimit](const QHash<QString, XiCell> &xi) {
        int capped = 0;
        for (const XiCell &cell : xi)
            if (cell.isFilled() && xiLimit.uids.contains(cell.playerUid))
                ++capped;
        QString text = note;
        if (xiLimit.max > 0 && capped > xiLimit.max)
            text += QStringLiteral("<br><span style=\"color:#e5484d;\">⚠️ %1</span>")
                        .arg(tr("%1 non-EU players in the starting XI, at most %2 are allowed.")
                                 .arg(capped)
                                 .arg(xiLimit.max));
        m_registrationNote->setText(text);
        m_registrationNote->setVisible(!text.isEmpty());
    };
    showNote(first.startingXi);

    // The injury comparison is always "all fit" against "without the injured",
    // whichever of the two is on the pitches.
    if (injured.empty()) {
        m_injuryBox->setVisible(false);
    } else {
        SquadResult otherFull;
        const SquadResult other = planInjured
                                      ? firstTeamOf(clubFit, secondFit, &otherFull, nullptr,
                                                    nullptr)
                                      : firstTeamOf(clubAll, secondAll, &otherFull, nullptr,
                                                    nullptr);
        fillInjuryBox(injured, planInjured ? first : other, planInjured ? other : first,
                      slotOrder, positions);
    }

    // A copy: the two-phase line-ups below still need the pool.
    m_signingTab->setSquad(tactic, firstPool);

    const DevelopmentSquads dev = m_context.squadBuilder().calculateDevelopmentSquads(
        secondPlayers, full.depthPool, positions, slotOrder, ratings, full.depthPlayerUids);

    for (TacticPitchWidget *pitch : {m_xiPitch, m_bTeamPitch, m_xiIpPitch, m_bTeamIpPitch,
                                     m_singleXiPitch, m_singleBPitch, m_secondXiPitch,
                                     m_youthXiPitch, m_teamPages[0].combined,
                                     m_teamPages[1].combined})
        pitch->setFmVersionId(m_context.fmVersionId());
    const bool twoPhase = m_context.definitions().isTwoPhaseTactic(tactic);
    // Two line-ups (FM27): one team at a time, switched above the pitches.
    // One line-up (FM24): starting XI and B-team next to each other.
    m_teamSwitch->setVisible(twoPhase);
    m_phaseSwitch->setVisible(twoPhase);
    m_twoPhase = twoPhase;
    m_hintToggle->setText(twoPhase ? tr("How the team is picked") : tr("Provably optimal"));
    m_hint->setText(twoPhase
        ? tr("Player selection considers both phases, playing time and natural positions. Players "
             "keep their side between the two line-ups as set under side switches; when two teams "
             "are almost level, the one with more natural specialists wins. Within the configured "
             "DWRS allowance, the same players are assigned by manual side preferences first, then "
             "short paths between phases. Pinned positions are kept.")
        : algorithmHint());
    m_viewControls->setVisible(twoPhase && m_tabs->currentIndex() == 0);
    applyPhaseView();
    m_phaseNote->setVisible(twoPhase);
    m_lineUpSettingsButton->setVisible(twoPhase);
    m_bridge = BridgeState();
    m_bridgeBar->setVisible(false);
    if (twoPhase) {
        // Two free line-ups: who plays and where in each is one optimisation
        // (SquadBuilder::calculateTwoPhaseSquad); depth, injuries and the
        // development squads below still use the out-of-possession line-up.
        const auto &lineUps = m_context.definitions().twoPhaseTactics().value(tactic);
        const int share = m_context.config().ipSharePercent();
        // Manual bridges of players no longer in the pool (sold, injured,
        // not registered) are left out.
        const auto storedInPool = [&](bool bTeam) {
            Bridges bridges;
            const Bridges stored = loadBridges(tactic, bTeam);
            for (const Player *player : firstPool) {
                const auto it = stored.constFind(player->uid);
                if (it != stored.cend())
                    bridges.insert(player->uid, *it);
            }
            return bridges;
        };
        const Bridges bridges = storedInPool(false);
        Bridges bTeamBridges = storedInPool(true);
        const TwoPhaseSquadResult squad = m_context.squadBuilder().calculateTwoPhaseSquad(
            firstPool, tactic, ratings, share / 100.0, true, bridges, xiLimit, bTeamBridges);
        // Only B-team bridges of players who are in the B-team count (the
        // others now start or are gone).
        for (auto it = bTeamBridges.begin(); it != bTeamBridges.end();) {
            if (squad.bTeamIp.value(squad.slotsOfUid.value(it.key()).first).playerUid != it.key())
                it = bTeamBridges.erase(it);
            else
                ++it;
        }
        m_bridge.tactic = tactic;
        m_bridge.pool = firstPool;
        m_bridge.share = share / 100.0;
        m_bridge.xiLimit = xiLimit;
        m_bridge.bridges = bridges;
        m_bridge.bTeamBridges = bTeamBridges;
        m_bridge.slotsOfUid = squad.slotsOfUid;
        for (const XiCell &cell : squad.bTeamIp) {
            if (cell.isFilled())
                m_bridge.bTeamUids.insert(cell.playerUid);
        }
        showNote(squad.startingOop); // the line-up actually shown
        m_bridge.current = SquadBuilder::startingValue(squad);
        m_bridge.optimum = bridges.isEmpty()
            ? m_bridge.current
            : SquadBuilder::startingValue(m_context.squadBuilder().calculateTwoPhaseSquad(
                  firstPool, tactic, ratings, share / 100.0, true, {}, xiLimit));
        m_bridge.bCurrent = SquadBuilder::bTeamValue(squad);
        m_bridge.bOptimum = bTeamBridges.isEmpty()
            ? m_bridge.bCurrent
            : SquadBuilder::bTeamValue(m_context.squadBuilder().calculateTwoPhaseSquad(
                  firstPool, tactic, ratings, share / 100.0, true, bridges, xiLimit));
        if (!bridges.isEmpty() || !bTeamBridges.isEmpty()) {
            const auto change = [](double loss) {
                return QLocale().toString(std::abs(loss) < 1e-9 ? 0.0 : -loss, 'f', 3);
            };
            m_bridgeNote->setText(
                tr("Adjusted by hand (%n players). DWRS change from the suggestion: "
                   "Starting XI %1 · B-Team %2.",
                   nullptr, static_cast<int>(bridges.size() + bTeamBridges.size()))
                    .arg(change(m_bridge.optimum - m_bridge.current),
                         change(m_bridge.bOptimum - m_bridge.bCurrent)));
            m_bridgeBar->setVisible(true);
        }
        const auto &slotMap = masterPositionMap(m_context.fmVersionId());
        const auto layoutOf = [&](const QHash<QString, QString> &lineUp) {
            QHash<QString, QStringList> strata;
            for (auto it = lineUp.cbegin(); it != lineUp.cend(); ++it) {
                if (it.key() != QLatin1String("GK"))
                    strata[slotMap.value(it.key()).stratum].append(it.key());
            }
            return strata;
        };
        // Under each name: his slot in the other line-up.
        const auto partnerTexts = [&](const QHash<QString, XiCell> &team, bool ipSide) {
            QHash<QString, QString> texts;
            for (auto it = team.cbegin(); it != team.cend(); ++it) {
                if (!it->isFilled())
                    continue;
                const auto pair = squad.slotsOfUid.value(it->playerUid);
                texts.insert(it.key(), ipSide ? tr("OOP: %1").arg(pair.second)
                                              : tr("IP: %1").arg(pair.first));
            }
            return texts;
        };
        m_xiPitch->setTeam(squad.startingOop, lineUps.oop, layoutOf(lineUps.oop), roleNames);
        m_xiPitch->setSlotSubtexts(partnerTexts(squad.startingOop, false));
        m_bTeamPitch->setTeam(squad.bTeamOop, lineUps.oop, layoutOf(lineUps.oop), roleNames);
        m_bTeamPitch->setSlotSubtexts(partnerTexts(squad.bTeamOop, false));
        m_xiIpPitch->setTeam(squad.startingIp, lineUps.ip, layoutOf(lineUps.ip), roleNames);
        m_xiIpPitch->setSlotSubtexts(partnerTexts(squad.startingIp, true));
        m_bTeamIpPitch->setTeam(squad.bTeamIp, lineUps.ip, layoutOf(lineUps.ip), roleNames);
        m_bTeamIpPitch->setSlotSubtexts(partnerTexts(squad.bTeamIp, true));
        // Combined view: one card per player of the team, paired by uid.
        const auto combinedCards = [&](const QHash<QString, XiCell> &ipTeam,
                                       const QHash<QString, XiCell> &oopTeam) {
            QList<TacticPitchWidget::CombinedCard> cards;
            for (const QString &ipSlot : lineUps.ipOrder) {
                const XiCell ipCell = ipTeam.value(ipSlot);
                if (!ipCell.isFilled())
                    continue;
                const QString oopSlot = squad.slotsOfUid.value(ipCell.playerUid).second;
                const XiCell oopCell = oopTeam.value(oopSlot);
                if (oopCell.playerUid != ipCell.playerUid)
                    continue;
                TacticPitchWidget::CombinedCard card;
                card.uid = ipCell.playerUid;
                card.name = ipCell.name;
                card.ipSlot = ipSlot;
                card.oopSlot = oopSlot;
                card.ipRating = ipCell.rating;
                card.oopRating = oopCell.rating;
                card.value = squad.valueOfUid.value(card.uid);
                card.ipOffPosition = ipCell.offPosition;
                card.oopOffPosition = oopCell.offPosition;
                cards.append(card);
            }
            return cards;
        };
        m_teamPages[0].combined->setCombinedTeam(combinedCards(squad.startingIp, squad.startingOop),
                                                 lineUps.ip, layoutOf(lineUps.ip), lineUps.oop,
                                                 layoutOf(lineUps.oop));
        m_teamPages[1].combined->setCombinedTeam(combinedCards(squad.bTeamIp, squad.bTeamOop),
                                                 lineUps.ip, layoutOf(lineUps.ip), lineUps.oop,
                                                 layoutOf(lineUps.oop));
        // For the bridge search by right-click.
        m_pitchTeams.insert(m_xiIpPitch, {squad.startingIp, lineUps.ip, lineUps.ipOrder, m_xiPitch, true});
        m_pitchTeams.insert(m_xiPitch, {squad.startingOop, lineUps.oop, lineUps.oopOrder, m_xiIpPitch, false});
        m_pitchTeams.insert(m_bTeamIpPitch, {squad.bTeamIp, lineUps.ip, lineUps.ipOrder, m_bTeamPitch, true});
        m_pitchTeams.insert(m_bTeamPitch, {squad.bTeamOop, lineUps.oop, lineUps.oopOrder, m_bTeamIpPitch, false});
        m_valueOfUid = squad.valueOfUid;
        m_phaseNote->setText(
            tr("%1 % in possession · %2 % out of possession. Within the DWRS allowance, manual side "
               "preferences come first, then short paths. Right-click to move.\n"
               "DWRS change from the assignment: Starting XI %3 · B-Team %4. Allowance per team: %5.")
                .arg(share).arg(100 - share)
                .arg(QLocale().toString(std::abs(squad.startingBridgeLoss) < 1e-9 ? 0.0 : -squad.startingBridgeLoss, 'f', 3))
                .arg(QLocale().toString(std::abs(squad.bTeamBridgeLoss) < 1e-9 ? 0.0 : -squad.bTeamBridgeLoss, 'f', 3))
                .arg(QLocale().toString(m_context.config().bridgeTolerance(), 'f', 2)));
        bool standIn = false;
        bool familiarity = false; // a stand-in's factor comes from his familiarity values
        const double offFactor = m_context.config().offPositionFactor();
        for (const auto *team : {&squad.startingIp, &squad.startingOop, &squad.bTeamIp,
                                 &squad.bTeamOop}) {
            for (const XiCell &cell : *team) {
                if (!cell.isFilled() || !cell.offPosition)
                    continue;
                standIn = true;
                familiarity |= std::abs(cell.positionFactor - offFactor) > 1e-9;
            }
        }
        {
            // Which side switches the automatic line-up allows, and empty
            // places (a lower familiarity cut-off may fill them).
            QString levelName;
            switch (SideSwitch::levelOf(m_context.config().sideSwitchRules())) {
            case SideSwitch::Level::Strict:
                levelName = tr("Strict");
                break;
            case SideSwitch::Level::Balanced:
                levelName = tr("Balanced");
                break;
            case SideSwitch::Level::Free:
                levelName = tr("Free");
                break;
            case SideSwitch::Level::Custom:
                levelName = tr("Custom");
                break;
            }
            QString extra = tr("Side switches between the line-ups: %1.").arg(levelName);
            int empty = 0;
            for (const auto *team : {&squad.startingOop, &squad.bTeamOop})
                for (const XiCell &cell : *team)
                    empty += cell.isFilled() ? 0 : 1;
            if (empty > 0)
                extra += QLatin1Char(' ')
                         + tr("%n place(s) stay empty. A lower familiarity cut-off lets more players "
                              "stand in.", "", empty);
            m_phaseNote->setText(m_phaseNote->text() + QLatin1Char('\n') + extra);
        }
        if (standIn)
            m_phaseNote->setText(
                m_phaseNote->text() + QLatin1Char('\n')
                + (familiarity
                       ? tr("Hatched role: the player is not fully familiar with this position, "
                            "so his value there is lowered (Settings → Squad and analysis).")
                       : tr("Hatched role: the player does not have this position and stands in there "
                            "(value × %1, Settings → Squad and analysis).")
                             .arg(QLocale().toString(offFactor, 'f', 2))));
    } else {
        m_singleXiPitch->setTeam(first.startingXi, positions, layout, roleNames);
        m_singleBPitch->setTeam(first.bTeam, positions, layout, roleNames);
        m_pitchTeams.insert(m_singleXiPitch,
                            {first.startingXi, positions, slotOrder, nullptr, false});
        m_pitchTeams.insert(m_singleBPitch, {first.bTeam, positions, slotOrder, nullptr, false});
    }
    m_pitchTactic = tactic;

    // Squad depth per missing starter: exactly one extra player, the others
    // may move (manual bridges stay).
    fillOutageTable(m_context.squadBuilder().replacementPlans(
                        firstPool, tactic, ratings, true,
                        twoPhase ? m_bridge.bridges : Bridges(), xiLimit),
                    twoPhase);
    m_secondXiTitle->setText(secondClub.isEmpty()
                                 ? tr("Second Team XI (from main club surplus)")
                                 : tr("Second Team XI (%1)").arg(secondClub));
    m_secondXiPitch->setTeam(dev.secondTeamXi, positions, layout, roleNames);
    m_youthXiPitch->setTeam(dev.youthXi, positions, layout, roleNames);

    // --- Depth options grouped by role, naturally sorted ---
    fillDepthTable(first.bestDepthOptions);

    fillSurplusTable(m_loanTable, dev.loanCandidates, true);
    fillSurplusTable(m_sellTable, dev.sellCandidates, false);
    m_loanBox->setVisible(!dev.loanCandidates.empty());
    m_sellBox->setVisible(!dev.sellCandidates.empty());
}

BestXiPage::Bridges BestXiPage::loadBridges(const QString &tactic, bool bTeam) const
{
    return loadManualBridges(m_context, tactic, nullptr, bTeam);
}

void BestXiPage::saveBridges(const QString &tactic, const Bridges &bridges, bool bTeam)
{
    const QString key = manualBridgesKey(tactic, bTeam);
    if (bridges.isEmpty()) {
        m_context.database().removeSetting(key);
        return;
    }
    QJsonObject obj;
    for (auto it = bridges.cbegin(); it != bridges.cend(); ++it)
        obj.insert(it.key(), QJsonArray{it->first, it->second});
    m_context.database().setSetting(key,
                                    QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Compact)));
}

void BestXiPage::applyPhaseView()
{
    if (!m_teamStack || !m_combinedLayout)
        return;
    const int selected = m_xiButton->isChecked() ? 0 : 1;
    // Return phase columns to their own team for Both, otherwise share the
    // comparison page just like Combined. Reparenting preserves pitch state.
    for (int t = 0; t < 2; ++t) {
        auto *row = qobject_cast<QHBoxLayout *>(m_teamStack->widget(t)->layout());
        row->addWidget(m_teamPages[t].ipColumn, 1);
        row->addWidget(m_teamPages[t].oopColumn, 1);
    }
    if (m_phaseView == InPossession || m_phaseView == OutOfPossession) {
        for (int t : {selected, 1 - selected})
            m_combinedLayout->addWidget(m_phaseView == InPossession
                ? m_teamPages[t].ipColumn : m_teamPages[t].oopColumn, 1);
    }
    m_xiIpTitle->setText(tr("Starting XI") + QStringLiteral(" · ") + tr("In possession"));
    m_bIpTitle->setText(tr("B-Team") + QStringLiteral(" · ") + tr("In possession"));
    m_xiTitle->setText(tr("Starting XI") + QStringLiteral(" · ") + tr("Out of possession"));
    m_bTitle->setText(tr("B-Team") + QStringLiteral(" · ") + tr("Out of possession"));
    m_teamStack->setCurrentIndex(!m_twoPhase ? 2 : m_phaseView == BothPhases ? selected : 3);
    m_combinedLayout->insertWidget(0, m_teamPages[selected].combinedColumn, 1);
    // FM24 page (index 2) always shows both teams side by side.
    for (int t = 0; t < 2; ++t) {
        const TeamPage &page = m_teamPages[t];
        page.combinedColumn->setVisible(m_phaseView == Combined);
        page.ipColumn->setVisible(m_phaseView == InPossession || m_phaseView == BothPhases);
        page.oopColumn->setVisible(m_phaseView == OutOfPossession || m_phaseView == BothPhases);
    }
    updatePitchLayout();
}

bool BestXiPage::eventFilter(QObject *object, QEvent *event)
{
    if (object == m_scroll->viewport() && event->type() == QEvent::Resize)
        updatePitchLayout();
    return PageBase::eventFilter(object, event);
}

void BestXiPage::updatePitchLayout()
{
    if (!m_teamStack || !m_combinedLayout)
        return;
    const int height = m_scroll->viewport()->height() - 48;
    for (TacticPitchWidget *pitch : {m_xiIpPitch, m_xiPitch, m_bTeamIpPitch, m_bTeamPitch,
                                     m_singleXiPitch, m_singleBPitch,
                                     m_teamPages[0].combined, m_teamPages[1].combined})
        pitch->fitToHeight(height);
    const int selected = m_xiButton->isChecked() ? 0 : 1;
    const bool bothTeams = m_scroll->viewport()->width() >= 800;
    for (int team = 0; team < 2; ++team) {
        const bool visible = bothTeams || team == selected;
        m_teamPages[team].combinedColumn->setVisible(m_twoPhase && m_phaseView == Combined && visible);
        m_teamPages[team].ipColumn->setVisible(m_twoPhase
            && (m_phaseView == BothPhases || (m_phaseView == InPossession && visible)));
        m_teamPages[team].oopColumn->setVisible(m_twoPhase
            && (m_phaseView == BothPhases || (m_phaseView == OutOfPossession && visible)));
    }
}

void BestXiPage::showBridgeMenu(const QString &uid, const QPoint &globalPos, int phases)
{
    const BridgeState state = m_bridge; // a rebuild may run while the menu is open
    const auto nameOf = [this](const QString &playerUid) {
        const Player *p = m_context.store().findByUid(playerUid);
        return p ? p->name : playerUid;
    };
    const auto delta = [](double value) {
        const QString text = QLocale().toString(value, 'f', 3);
        return value >= 0.0005 ? QStringLiteral("+") + text : value <= -0.0005 ? text : QStringLiteral("±0");
    };
    const bool bTeam = state.bTeamUids.contains(uid);
    const Bridges &teamBridges = bTeam ? state.bTeamBridges : state.bridges;
    const double teamCurrent = bTeam ? state.bCurrent : state.current;
    const double teamOptimum = bTeam ? state.bOptimum : state.optimum;
    PlayerActions::showContextMenu(m_context, this, uid, globalPos, [&](QMenu &menu) {
        const QPair<QString, QString> mine = state.slotsOfUid.value(uid);
        const bool scoutIp = (phases & 1) != 0;
        TacticPitchWidget *scoutPitch = bTeam ? (scoutIp ? m_bTeamIpPitch : m_bTeamPitch)
                                              : (scoutIp ? m_xiIpPitch : m_xiPitch);
        addScoutActions(menu, scoutPitch, scoutIp ? mine.first : mine.second);
        for (const bool ipPhase : {true, false}) {
            if ((phases & (ipPhase ? 1 : 2)) == 0)
                continue;
            const QString current = ipPhase ? mine.first : mine.second;
            QMenu *sub = menu.addMenu(ipPhase
                                          ? tr("↔ Change in-possession place (now %1)").arg(current)
                                          : tr("↔ Change out-of-possession place (now %1)").arg(current));
            const QList<BridgeOption> options = m_context.squadBuilder().bridgeOptions(
                state.pool, state.tactic, m_context.ratings(), state.share, state.bridges, uid,
                ipPhase, true, state.xiLimit, state.bTeamBridges);
            if (options.isEmpty()) {
                sub->addAction(tr("No other place possible (position missing)"))
                    ->setEnabled(false);
            } else {
                auto *caption = sub->addAction(bTeam
                                                   ? tr("Place · swap with · DWRS points of the B-Team")
                                                   : tr("Place · swap with · DWRS points of the XI"));
                caption->setEnabled(false);
                sub->addSeparator();
            }
            for (const BridgeOption &option : options) {
                const QString text =
                    option.swapUid.isEmpty()
                        ? tr("%1 (free) · %2").arg(option.slot, delta(option.total - teamCurrent))
                        : tr("%1 · %2 · %3")
                              .arg(option.slot, nameOf(option.swapUid),
                                   delta(option.total - teamCurrent));
                const Bridges bridges = option.bridges;
                const QString tactic = state.tactic;
                sub->addAction(text, this, [this, tactic, bridges, bTeam] {
                    saveBridges(tactic, bridges, bTeam);
                    rebuild();
                });
            }
        }
        if (teamBridges.contains(uid)) {
            menu.addAction(tr("↺ Leave %1 to the analyzer again").arg(nameOf(uid)), this,
                           [this, uid, bTeam, tactic = state.tactic] {
                               Bridges bridges = loadBridges(tactic, bTeam);
                               bridges.remove(uid);
                               saveBridges(tactic, bridges, bTeam);
                               rebuild();
                           });
        }
        if (!teamBridges.isEmpty()) {
            menu.addAction(tr("↺ Restore the analyzer's suggestion (%1)")
                               .arg(delta(teamOptimum - teamCurrent)),
                           this, [this, bTeam, tactic = state.tactic] {
                               saveBridges(tactic, {}, bTeam);
                               rebuild();
                           });
        }
    });
}

bool BestXiPage::hasBridgeMenu(const QString &uid) const
{
    return !m_bridge.tactic.isEmpty() && m_bridge.slotsOfUid.contains(uid);
}

void BestXiPage::fillInjuryBox(const std::vector<const Player *> &injured,
                               const SquadResult &allFit, const SquadResult &withoutInjured,
                               const QStringList &slotOrder,
                               const QHash<QString, QString> &positions)
{
    const auto roleNames = m_context.definitions().roleDisplayMap();
    const auto total = [](const QHash<QString, XiCell> &team) {
        double sum = 0.0;
        for (const XiCell &cell : team)
            sum += cell.rating;
        return sum;
    };

    QStringList names;
    for (const Player *player : injured)
        names << QStringLiteral("<a href=\"%1\" style=\"color:%3\">%2</a>")
                     .arg(player->uid.toHtmlEscaped(), player->name.toHtmlEscaped(),
                          m_theme.text().name());
    const double xiLoss = roundDwrs(total(allFit.startingXi) - total(withoutInjured.startingXi));
    const double bLoss = roundDwrs(total(allFit.bTeam) - total(withoutInjured.bTeam));
    QString text = (m_planInjuredCheck->isChecked() ? tr("Planned in despite injury: %1.")
                                                    : tr("Not planned in: %1."))
                       .arg(names.join(QStringLiteral(", ")));
    if (xiLoss == 0 && bLoss == 0)
        text += QLatin1Char(' ') + tr("Starting XI and B-team stay just as strong.");
    else
        text += QLatin1Char(' ')
                + tr("This is how the squad makes up for it — starting XI %1, B-team %2 "
                     "DWRS points (sum over all positions):")
                      .arg(xiLoss > 0 ? QStringLiteral("−%1").arg(formatDwrs(xiLoss))
                                      : QStringLiteral("±0"))
                      .arg(bLoss > 0 ? QStringLiteral("−%1").arg(formatDwrs(bLoss))
                                     : bLoss < 0 ? QStringLiteral("+%1").arg(formatDwrs(-bLoss))
                                                 : QStringLiteral("±0"));
    m_injuryNote->setText(text);
    m_injuryBox->setTitle(tr("Long-term injured (%1)").arg(injured.size()));

    struct Change {
        QString team;
        QString slot;
        XiCell before;
        XiCell after;
    };
    QList<Change> changes;
    // Slots sharing a role are compared as a group, so a player who merely
    // switches sides (DMCL <-> DMCR) is no change: only who left the group is
    // paired with who joined it.
    const auto collect = [&](const QString &team, const QHash<QString, XiCell> &before,
                             const QHash<QString, XiCell> &after) {
        QStringList done;
        for (const QString &slot : slotOrder) {
            const QString role = positions.value(slot);
            if (done.contains(role))
                continue;
            done << role;
            QStringList groupSlots;
            for (const QString &s : slotOrder)
                if (positions.value(s) == role)
                    groupSlots << s;
            QList<QPair<QString, XiCell>> left;
            QList<XiCell> joined;
            for (const QString &s : groupSlots) {
                const XiCell a = before.value(s);
                const bool stays = std::any_of(groupSlots.cbegin(), groupSlots.cend(),
                                               [&](const QString &o) {
                                                   return after.value(o).playerUid == a.playerUid;
                                               });
                if (!stays)
                    left.append({s, a});
                const XiCell b = after.value(s);
                const bool was = std::any_of(groupSlots.cbegin(), groupSlots.cend(),
                                             [&](const QString &o) {
                                                 return before.value(o).playerUid == b.playerUid;
                                             });
                if (!was)
                    joined.append(b);
            }
            for (qsizetype i = 0; i < left.size() && i < joined.size(); ++i)
                changes.append({team, left.at(i).first, left.at(i).second, joined.at(i)});
        }
    };
    collect(tr("Starting XI"), allFit.startingXi, withoutInjured.startingXi);
    collect(tr("B-Team"), allFit.bTeam, withoutInjured.bTeam);

    // Visible before filling, so the columns are measured with the final style.
    m_injuryBox->setVisible(true);
    m_injuryTable->setVisible(!changes.isEmpty());
    m_injuryTable->clearContents();
    m_injuryTable->setRowCount(static_cast<int>(changes.size()));
    const auto playerItem = [](const XiCell &cell) {
        auto *item = new QTableWidgetItem(cell.isFilled() ? cell.name : tr("— unfilled —"));
        item->setData(Qt::UserRole, cell.playerUid);
        return item;
    };
    const auto dwrsItem = [](const XiCell &cell) {
        auto *item = new NumericItem(cell.isFilled() ? formatDwrsPercent(cell.rating)
                                                     : QStringLiteral("–"),
                                     cell.rating);
        const CellStyle style = dwrsCellStyle(cell.rating);
        if (cell.isFilled() && style.isValid()) {
            item->setBackground(style.background);
            item->setForeground(style.text);
        }
        return item;
    };
    int row = 0;
    for (const Change &change : changes) {
        const QString role = positions.value(change.slot);
        m_injuryTable->setItem(row, 0, new QTableWidgetItem(change.team));
        m_injuryTable->setItem(row, 1, new QTableWidgetItem(change.slot));
        m_injuryTable->setItem(row, 2, new QTableWidgetItem(roleNames.value(role, role)));
        auto *before = playerItem(change.before);
        if (const Player *p = m_context.store().findByUid(change.before.playerUid);
            p && p->longTermInjured)
            before->setText(tr("%1 (injured)").arg(before->text()));
        m_injuryTable->setItem(row, 3, before);
        m_injuryTable->setItem(row, 4, dwrsItem(change.before));
        m_injuryTable->setItem(row, 5, playerItem(change.after));
        m_injuryTable->setItem(row, 6, dwrsItem(change.after));
        const double delta = roundDwrs(change.after.rating - change.before.rating);
        m_injuryTable->setItem(row, 7, new NumericItem(formatDwrsDelta(delta), delta));
        ++row;
    }
    // Size the table to its rows: no inner scrollbar, no dead space.
    int height = m_injuryTable->horizontalHeader()->sizeHint().height()
                 + 2 * m_injuryTable->frameWidth();
    for (int r = 0; r < row; ++r)
        height += m_injuryTable->rowHeight(r);
    m_injuryTable->setFixedHeight(height);
}

void BestXiPage::fillSurplusTable(QTableWidget *table,
                                  const std::vector<const Player *> &players,
                                  bool includeTalent)
{
    // Port of legacy create_detailed_surplus_df.
    const RoleRatings &ratings = m_context.ratings();
    const auto roleNames = m_context.definitions().roleDisplayMap();
    const int outfielderCap = m_context.config().ageThreshold(QStringLiteral("outfielder"));
    const int goalkeeperCap = m_context.config().ageThreshold(QStringLiteral("goalkeeper"));

    table->setSortingEnabled(false);
    table->clearContents();
    table->setRowCount(static_cast<int>(players.size()));
    int row = 0;
    for (const Player *player : players) {
        double bestDwrs = 0.0;
        QString bestRole;
        for (const QString &role : player->assignedRoles) {
            const double rating = ratings.value(role).value(player->uid, 0.0);
            if (rating > bestDwrs) {
                bestDwrs = rating;
                bestRole = role;
            }
        }

        int column = 0;
        auto *nameItem = new NameItem(player->name);
        nameItem->setData(Qt::UserRole, player->uid);
        table->setItem(row, column++, nameItem);
        table->setItem(row, column++,
                       new NumericItem(QString::number(player->age), player->age));
        table->setItem(row, column++, new QTableWidgetItem(GameTerms::positions(player->positionRaw)));
        table->setItem(row, column++,
                       new QTableWidgetItem(bestRole.isEmpty()
                                                ? QStringLiteral("–")
                                                : roleNames.value(bestRole, bestRole)));
        auto *dwrsItem = new NumericItem(formatDwrsPercent(bestDwrs), bestDwrs);
        if (bestDwrs > 0.0) {
            const CellStyle dwrsStyle = dwrsCellStyle(bestDwrs);
            dwrsItem->setBackground(dwrsStyle.background);
            dwrsItem->setForeground(dwrsStyle.text);
        }
        table->setItem(row, column++, dwrsItem);
        if (includeTalent) {
            const double ageCap =
                TalentEngine::ageCapForPlayer(*player, outfielderCap, goalkeeperCap);
            const double talent = TalentEngine::talentForPlayer(m_context.definitions(),
                                                                *player, bestDwrs, ageCap);
            auto *item = new NumericItem(QString::number(qRound(talent)), talent);
            const CellStyle style = rainbowCellStyle(talent);
            if (style.isValid()) {
                item->setBackground(style.background);
                item->setForeground(style.text);
            }
            table->setItem(row, column++, item);
        }
        const auto attrItem = [player](Attr attr) {
            const int value = static_cast<int>(player->attrMean(idx(attr)));
            auto *item = new NumericItem(QString::number(value), value);
            const CellStyle style = attributeCellStyle(value);
            if (style.isValid()) {
                item->setBackground(style.background);
                item->setForeground(style.text);
            }
            return item;
        };
        table->setItem(row, column++, attrItem(Attr::Determination));
        table->setItem(row, column++, attrItem(Attr::WorkRate));
        table->setItem(row, column++,
                       new QTableWidgetItem(player->transferStatus ? tr("yes") : tr("no")));
        table->setItem(row, column++,
                       new QTableWidgetItem(player->loanStatus ? tr("yes") : tr("no")));
        ++row;
    }
    table->setSortingEnabled(true);
    table->resizeColumnsToContents();
}

void BestXiPage::fillDepthTable(const QHash<QString, QList<DepthOption>> &options)
{
    const auto roleNames = m_context.definitions().roleDisplayMap();
    const bool twoPhase = m_context.definitions().hasRolePhases();

    if (options.isEmpty()) {
        m_depthEmpty->setText(
            tr("No further players suitable as depth options for this tactic."));
        m_depthEmpty->setVisible(true);
        for (int i = 0; i < 2; ++i) {
            m_depthTables[i]->setVisible(false);
            m_depthTables[i]->setRowCount(0);
            m_depthCaptions[i]->setVisible(false);
        }
        return;
    }
    m_depthEmpty->setVisible(false);

    // Natural pitch order; FM27: with ball left, without ball right.
    const QStringList roles = m_context.definitions().sortRolesByPhase(options.keys());
    QStringList split[2];
    for (const QString &role : roles) {
        const bool oop = twoPhase
                         && m_context.definitions().rolePhase(role) == QLatin1String("oop");
        split[oop ? 1 : 0] << role;
    }

    for (int i = 0; i < 2; ++i) {
        QTableWidget *table = m_depthTables[i];
        const QStringList &tableRoles = split[i];
        const bool show = !tableRoles.isEmpty();
        table->setVisible(show);
        m_depthCaptions[i]->setVisible(show && twoPhase);
        int rowCount = 0;
        for (const QString &role : tableRoles)
            rowCount += options.value(role).size();
        table->setSortingEnabled(false);
        table->clearContents();
        table->setRowCount(rowCount);
        int row = 0;
        for (const QString &role : tableRoles) {
            // In the split view the phase is in the caption; drop the suffix.
            QString roleName = roleNames.value(role, role);
            if (twoPhase) {
                roleName.remove(QStringLiteral(" (%1)").arg(Definitions::phaseTag(QStringLiteral("ip"))));
                roleName.remove(QStringLiteral(" (%1)").arg(Definitions::phaseTag(QStringLiteral("oop"))));
            }
            for (const DepthOption &option : options.value(role)) {
                int column = 0;
                table->setItem(row, column++, new QTableWidgetItem(roleName));

                auto *nameItem = new NameItem(option.name);
                nameItem->setData(Qt::UserRole, option.playerUid);
                table->setItem(row, column++, nameItem);

                table->setItem(row, column++,
                               new NumericItem(QString::number(option.age), option.age));

                auto *dwrsItem = new NumericItem(formatDwrsPercent(option.rating),
                                                 option.rating);
                dwrsItem->setTextAlignment(Qt::AlignCenter);
                const CellStyle style = dwrsCellStyle(option.rating);
                if (style.isValid()) {
                    dwrsItem->setBackground(style.background);
                    dwrsItem->setForeground(style.text);
                }
                table->setItem(row, column++, dwrsItem);

                table->setItem(row, column++,
                               new QTableWidgetItem(option.apt.isEmpty() ? QStringLiteral("–")
                                                                         : option.apt));
                ++row;
            }
        }
        table->setSortingEnabled(true);
        fitTableToContents(table, /*fixedWidth*/ true);
    }
}

} // namespace fm
