#include "MainWindow.h"

#include "core/Currency.h"
#include "core/RatingsUpdater.h"
#include "core/Constants.h"

#include "LiveSaveWatcher.h"

#include "widgets/ClubHeaderBar.h"

#include "AboutDialog.h"
#include "AppContext.h"
#include "NewSaveWizard.h"
#include "ScreenshotTour.h"
#include "WelcomeWizard.h"
#include "SaveLibrary.h"
#include "StartScreen.h"
#include "UpdateChecker.h"
#include "UpdateDialog.h"
#include "WhatsNewDialog.h"
#include "widgets/DropZone.h"
#include "widgets/TacticPitchWidget.h"
#include "pages/AssignRolesPage.h"
#include "pages/BestXiPage.h"
#include "pages/DashboardPage.h"
#include "pages/DwrsProgressPage.h"
#include "pages/EditPlayerPage.h"
#include "pages/NationalBestXiPage.h"
#include "pages/NationalCallupPage.h"
#include "pages/RegistrationPage.h"
#include "pages/NationalDashboardPage.h"
#include "pages/NationalSquadMatrixPage.h"
#include "pages/NationalSquadSelectionPage.h"
#include "pages/TrainingPlanPage.h"
#include "pages/NewRolePage.h"
#include "pages/NewTacticPage.h"
#include "pages/PlaceholderPage.h"
#include "pages/PlayerComparisonPage.h"
#include "pages/PlayerProfilePage.h"
#include "pages/RoleAnalysisPage.h"
#include "pages/SettingsPage.h"
#include "pages/SquadMatrixPage.h"
#include "pages/TacticExplorerPage.h"
#include "pages/TransfersPage.h"
#include "theming/ThemeManager.h"
#include "widgets/BusyProgressDialog.h"
#include "widgets/CommandPalette.h"
#include "widgets/LineIcons.h"
#include "core/Utils.h"
#include "core/Database.h"
#include "core/Version.h"
#include "core/GameTerms.h"

#include <QAction>
#include <QTimer>
#include <QActionGroup>
#include <QButtonGroup>
#include <QSet>
#include <QApplication>
#include <QCloseEvent>
#include <QComboBox>
#include <QCompleter>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFileDialog>
#include <QIcon>
#include <QLocale>
#include <QMimeData>
#include <QMenu>
#include <QMenuBar>
#include <QPixmap>
#include <QProcess>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPointer>
#include <QPushButton>
#include <QShortcut>
#include <QStackedWidget>
#include <QStatusBar>
#include <QTabBar>
#include <QToolButton>
#include <QVBoxLayout>
#include <QtConcurrentRun>

namespace fm {

MainWindow::MainWindow(AppContext &context, ThemeManager &theme, QWidget *parent)
    : QMainWindow(parent)
    , m_context(context)
    , m_theme(theme)
{
    setWindowTitle(appName());
    // Every pitch draws role-dependent card shifts of the open save's roles.
    TacticPitchWidget::setShiftSource([this](const QString &role, const QString &slot) {
        return m_context.definitions().roleShiftPercent(role, slot);
    });
    TacticPitchWidget::setColorRowSource([this](const QString &role) {
        return m_context.definitions().roleDrawingRow(role);
    });
    // Small portraits on the pitch cards, only with the graphics folder on.
    TacticPitchWidget::setPortraitSource([this](const QString &uid, int size) {
        return m_context.graphics().portrait(uid, size);
    });
    resize(1600, 950);
    setMinimumSize(1100, 700);
    setAcceptDrops(true); // drop an FM export anywhere to import it
    if (!m_context.paths().windowGeometry().isEmpty())
        restoreGeometry(m_context.paths().windowGeometry());

    auto *central = new QWidget(this);
    auto *rootLayout = new QHBoxLayout(central);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    buildMenuBar();

    buildSidebar();
    rootLayout->addWidget(findChild<QFrame *>(QStringLiteral("sidebar")));

    // Header bar (club/national identity + active save) above the pages —
    // the port of legacy display_custom_header.
    auto *contentColumn = new QVBoxLayout;
    contentColumn->setContentsMargins(0, 0, 0, 0);
    contentColumn->setSpacing(0);
    // Club header: crest and name on a block in the club colors, then
    // navigation, breadcrumb, search and import on the neutral part.
    m_headerBar = new ClubHeaderBar(m_theme, central);
    auto *headerBar = m_headerBar;
    auto *headerLayout = new QHBoxLayout(headerBar);
    headerLayout->setContentsMargins(0, 0, 20, 0);
    headerLayout->setSpacing(12);
    headerLayout->addWidget(m_headerBar->identityWidget());
    headerLayout->addSpacing(ClubHeaderBar::kBlockTail - 4);

    // Browser-style navigation, present above every page: Back / Forward / Home.
    auto *navLayout = new QHBoxLayout;
    navLayout->setSpacing(4);
    const auto makeNavButton = [&](const QString &glyph, const QString &toolTip,
                                   void (MainWindow::*slot)()) {
        auto *button = new QToolButton(headerBar);
        button->setObjectName(QStringLiteral("navButton"));
        button->setProperty("lineIcon", glyph);
        button->setIconSize(QSize(16, 16));
        button->setToolTip(toolTip);
        button->setCursor(Qt::PointingHandCursor);
        button->setFocusPolicy(Qt::NoFocus); // never steal focus from page inputs
        connect(button, &QToolButton::clicked, this, slot);
        navLayout->addWidget(button);
        return button;
    };
    m_backButton =
        makeNavButton(QStringLiteral("arrow-left"), tr("Back (Alt+←)"), &MainWindow::goBack);
    m_forwardButton = makeNavButton(QStringLiteral("arrow-right"), tr("Forward (Alt+→)"),
                                    &MainWindow::goForward);
    m_homeButton =
        makeNavButton(QStringLiteral("home"), tr("Home (Alt+Home)"), &MainWindow::goHome);
    const auto tintNavButtons = [this] {
        QColor color = m_theme.text();
        color.setAlphaF(0.80);
        for (QToolButton *button : {m_backButton, m_forwardButton, m_homeButton})
            button->setIcon(LineIcons::icon(button->property("lineIcon").toString(), color, 16,
                                            devicePixelRatioF()));
    };
    tintNavButtons();
    connect(&m_theme, &ThemeManager::themeChanged, this, tintNavButtons);
    headerLayout->addLayout(navLayout);
    new QShortcut(QKeySequence(Qt::ALT | Qt::Key_Left), this, this, &MainWindow::goBack);
    new QShortcut(QKeySequence(Qt::ALT | Qt::Key_Right), this, this, &MainWindow::goForward);
    new QShortcut(QKeySequence(Qt::ALT | Qt::Key_Home), this, this, &MainWindow::goHome);
    qApp->installEventFilter(this);

    m_breadcrumb = new QLabel(headerBar);
    m_breadcrumb->setObjectName(QStringLiteral("breadcrumb"));
    headerLayout->addWidget(m_breadcrumb, 1);

    // Ctrl+K: search players, pages and actions in one field.
    m_paletteButton = new QPushButton(headerBar);
    m_paletteButton->setObjectName(QStringLiteral("paletteButton"));
    m_paletteButton->setText(tr("Players, pages, actions …    Ctrl+K"));
    m_paletteButton->setCursor(Qt::PointingHandCursor);
    m_paletteButton->setFocusPolicy(Qt::NoFocus);
    connect(m_paletteButton, &QPushButton::clicked, this, &MainWindow::openPalette);
    headerLayout->addWidget(m_paletteButton);
    auto *paletteShortcut = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_K), this);
    connect(paletteShortcut, &QShortcut::activated, this, &MainWindow::openPalette);
    auto *findShortcut = new QShortcut(QKeySequence::Find, this);
    connect(findShortcut, &QShortcut::activated, this, &MainWindow::openPalette);

    m_importButton = new QPushButton(tr("Import"), headerBar);
    m_importButton->setObjectName(QStringLiteral("headerPrimary"));
    m_importButton->setToolTip(tr("Read player data (Ctrl+I). You can also simply drop a "
                                  "file onto the window."));
    m_importButton->setCursor(Qt::PointingHandCursor);
    m_importButton->setFocusPolicy(Qt::NoFocus);
    connect(m_importButton, &QPushButton::clicked, this, [this] { importExport({}); });
    headerLayout->addWidget(m_importButton);
    contentColumn->addWidget(headerBar);

    // Tabs of the active sidebar group (Navigation): one per page of the group.
    m_tabStrip = new QFrame(central);
    m_tabStrip->setObjectName(QStringLiteral("pageTabStrip"));
    auto *tabLayout = new QHBoxLayout(m_tabStrip);
    tabLayout->setContentsMargins(18, 6, 18, 0);
    m_tabBar = new QTabBar(m_tabStrip);
    m_tabBar->setExpanding(false);
    m_tabBar->setDrawBase(false);
    m_tabBar->setUsesScrollButtons(true);
    m_tabBar->setCursor(Qt::PointingHandCursor);
    m_tabBar->setFocusPolicy(Qt::NoFocus);
    tabLayout->addWidget(m_tabBar);
    tabLayout->addStretch(1);
    m_tabStrip->setVisible(false);
    contentColumn->addWidget(m_tabStrip);
    connect(m_tabBar, &QTabBar::currentChanged, this, [this](int index) {
        if (!m_updatingTabs && index >= 0)
            navigateTo(m_tabBar->tabData(index).toString());
    });

    // Non-blocking hints (e.g. outdated ratings) instead of pop-ups.
    m_noticeBar = new QFrame(central);
    m_noticeBar->setObjectName(QStringLiteral("noticeBar"));
    auto *noticeLayout = new QHBoxLayout(m_noticeBar);
    noticeLayout->setContentsMargins(14, 8, 10, 8);
    noticeLayout->setSpacing(10);
    m_noticeText = new QLabel(m_noticeBar);
    m_noticeText->setWordWrap(true);
    noticeLayout->addWidget(m_noticeText, 1);
    m_noticeLater = new QPushButton(tr("Later"), m_noticeBar);
    m_noticeAction = new QPushButton(m_noticeBar);
    m_noticeAction->setObjectName(QStringLiteral("headerPrimary"));
    noticeLayout->addWidget(m_noticeLater);
    noticeLayout->addWidget(m_noticeAction);
    connect(m_noticeLater, &QPushButton::clicked, m_noticeBar, &QWidget::hide);
    connect(m_noticeAction, &QPushButton::clicked, this, [this] {
        m_noticeBar->hide();
        if (m_noticeCallback)
            m_noticeCallback();
    });
    m_noticeBar->hide();
    auto *noticeWrap = new QHBoxLayout;
    noticeWrap->setContentsMargins(18, 10, 18, 0);
    noticeWrap->addWidget(m_noticeBar);
    contentColumn->addLayout(noticeWrap);

    m_stack = new QStackedWidget(central);
    contentColumn->addWidget(m_stack, 1);

    m_toast = new QLabel(central);
    m_toast->setObjectName(QStringLiteral("toast"));
    m_toast->setWordWrap(true);
    m_toast->setMaximumWidth(460);
    m_toast->hide();
    m_toastTimer.setSingleShot(true);
    connect(&m_toastTimer, &QTimer::timeout, m_toast, &QWidget::hide);
    // Reads the followed FM27 save in whenever the game wrote a newer one.
    new LiveSaveWatcher(m_context, this, [this](const QString &text) { showToast(text); });

    m_palette = new CommandPalette(this);
    rootLayout->addLayout(contentColumn, 1);
    setCentralWidget(central);

    updateDbLabel();
    updateHeader();
    m_seenStoreGeneration = m_context.storeGeneration(); // no page holds rows yet

    m_welcomeTimer.setSingleShot(true);
    m_welcomeTimer.setInterval(600);
    connect(&m_welcomeTimer, &QTimer::timeout, this, &MainWindow::maybeShowWelcome);
    QTimer::singleShot(0, this, &MainWindow::maybeShowWelcome);

    // After the welcome assistant had its turn: never in the same moment.
    m_updateTimer.setSingleShot(true);
    m_updateTimer.setInterval(2500);
    connect(&m_updateTimer, &QTimer::timeout, this, &MainWindow::runStartupUpdateStep);
    m_updateTimer.start();

    connect(&m_context.graphics(), &GraphicsLibrary::stateChanged, this, [this] {
        for (TacticPitchWidget *pitch : findChildren<TacticPitchWidget *>())
            pitch->update();
        updateHeader(); // the crest may come from the graphics folder
        updateDbLabel(); // and the save switcher shows the same crest
    });
    connect(&m_context, &AppContext::navigationRequested, this, &MainWindow::navigateTo);
    connect(&m_context, &AppContext::ratingRecalcRequested, this, &MainWindow::requestFullRecalc);
    connect(&m_context, &AppContext::databaseChanged, this, [this](const QString &) {
        // The player store was replaced with the new save's (no dataChanged()
        // precedes this): every page drops its Player* right away. Hidden pages
        // rebuild when opened (navigateTo refreshes them); the visible page is
        // refreshed exactly once, after the save-specific updates below.
        releaseAllStoreRows();
        updateDbLabel();
        updateHeader();
        m_searchModelDirty = true;
        m_noticeBar->hide(); // hints belong to the previous save
        // Another FM version may offer other pages ("New Role" only where
        // roles can be added). Rebuilding the menu navigates to its first
        // page, which refreshes that page already.
        const int navigationsBefore = m_navigationCount;
        if (fmDataVersion(m_context.fmVersionId()).customRoles != m_sidebarCustomRoles)
            rebuildMenu();
        if (m_navigationCount == navigationsBefore) {
            if (auto *visible = qobject_cast<PageBase *>(m_stack->currentWidget()))
                visible->refresh();
        }
        // Another database: earlier steps (e.g. a player's profile) may not
        // exist here, so the history starts over.
        resetHistory();
        offerRecalcIfOutdated();
        maybeShowWelcome();
    });
    connect(&m_context, &AppContext::dataChanged, this, [this] {
        m_searchModelDirty = true;
        updateDbLabel();
        updateHeader();
        // Drop stale Player* before anything can access them. Hidden pages
        // rebuild on next activation, the visible one right here. The visible
        // page releases too only when the store was really replaced; after an
        // in-place update its pointers stay valid and it keeps its state
        // (e.g. a registration proposal) through the refresh.
        auto *current = qobject_cast<PageBase *>(m_stack->currentWidget());
        if (m_context.storeGeneration() != m_seenStoreGeneration) {
            releaseAllStoreRows();
        } else {
            for (PageBase *page : std::as_const(m_pages)) {
                if (page != current)
                    page->releaseStoreRows();
            }
        }
        if (current)
            current->refresh();
        // Not right here: dataChanged fires in the middle of an import's last
        // step, and an assistant opened inside it would hold that step until
        // it closes. Shortly afterwards, once the import is done.
        m_welcomeTimer.start();
    });
    connect(&m_recalcWatcher, &QFutureWatcher<RatingsUpdater::Result>::finished, this, [this] {
        const RatingsUpdater::Result result = m_recalcWatcher.result();
        if (m_recalcDialog) {
            m_recalcDialog->finish();
            m_recalcDialog = nullptr;
        }
        if (!result.success) {
            QMessageBox::critical(this, tr("Recalculation"), result.error);
            return;
        }
        showToast(tr("DWRS recalculated: %1 ratings, %2 changed entries saved.")
                      .arg(result.computed)
                      .arg(result.inserted));
        // Every stored rating now follows the current formula.
        m_context.database().setSetting(QStringLiteral("dwrs_scheme"),
                                        QString::number(kDwrsSchemeVersion));
        // A recalc only writes ratings; the players are unchanged.
        m_context.reloadRatings();
        // The profile changed while this run used the previous one: run again.
        if (m_context.ratingSnapshot() && m_context.ratingSnapshot()->cacheKey() != m_recalcBasis)
            QTimer::singleShot(0, this, &MainWindow::startDwrsRecalc);
    });

    navigateTo(QStringLiteral("dashboard"));
    // After the window is up, so the question appears on top of it.
    QTimer::singleShot(0, this, &MainWindow::offerRecalcIfOutdated);
}

void MainWindow::requestFullRecalc()
{
    // An import or partial recalc still writes ratings: run right after it.
    if (m_recalcWatcher.isRunning() || m_context.hasRunningBackgroundTask()) {
        if (!m_recalcWatcher.isRunning())
            QTimer::singleShot(500, this, &MainWindow::requestFullRecalc);
        return; // a running full recalc re-runs itself for the new profile
    }
    startDwrsRecalc();
}

bool MainWindow::askRatingProfileDecision()
{
    if (!m_context.ratingDecisionPending())
        return false;
    QMessageBox box(this);
    box.setIcon(QMessageBox::Question);
    box.setWindowTitle(tr("New FM27 rating profile"));
    box.setText(tr("There is a new rating profile for FM27: “DWRS FM27 · harvestgreen22” "
                   "(provisional)."));
    box.setInformativeText(
        tr("It is based on measurements in FM27 matches and separates roles more "
           "clearly. Values have one decimal. Switching recalculates all ratings of "
           "this save; the history marks the switch. You can change the profile at any "
           "time under Settings → DWRS rating."));
    auto *useNew = box.addButton(tr("Use new profile"), QMessageBox::AcceptRole);
    box.addButton(tr("Keep previous"), QMessageBox::RejectRole);
    box.setDefaultButton(useNew);
    box.exec();
    QString error;
    if (box.clickedButton() == useNew)
        error = m_context.activateRatingProfile(QStringLiteral("dwrs-fm27-harvestgreen22"));
    else
        error = m_context.keepPreviousRatingProfile();
    if (!error.isEmpty())
        QMessageBox::warning(this, tr("Rating profile"), error);
    return true;
}

void MainWindow::offerRecalcIfOutdated()
{
    if (askRatingProfileDecision())
        return;
    // The built-in profile of this save got new data: recalculate right away.
    if (m_context.takeBuiltinRatingUpdate() && m_context.store().size() > 0) {
        startDwrsRecalc();
        return;
    }
    Database &db = m_context.database();
    // Databases without the setting predate it: their ratings are scheme 1.
    if (db.setting(QStringLiteral("dwrs_scheme"), QStringLiteral("1")).toInt()
        >= kDwrsSchemeVersion)
        return;
    if (m_context.store().size() == 0) {
        // Nothing stored yet: every future rating uses the current formula.
        db.setSetting(QStringLiteral("dwrs_scheme"), QString::number(kDwrsSchemeVersion));
        return;
    }
    showNotice(tr("The DWRS calculation has been improved (goalkeepers are rated on all "
                  "goalkeeping attributes). The ratings in this save still come from the "
                  "old calculation."),
               tr("Recalculate now"), [this] { startDwrsRecalc(); });
}

void MainWindow::buildSidebar()
{
    auto *sidebar = new QFrame(this);
    sidebar->setObjectName(QStringLiteral("sidebar"));
    sidebar->setFixedWidth(256);

    auto *layout = new QVBoxLayout(sidebar);
    layout->setContentsMargins(10, 14, 10, 12);
    layout->setSpacing(8);

    // The open save, click for recent saves / all saves / a new one.
    m_saveSwitcher = new QToolButton(sidebar);
    m_saveSwitcher->setObjectName(QStringLiteral("saveSwitcher"));
    m_saveSwitcher->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    m_saveSwitcher->setIconSize(QSize(32, 32));
    m_saveSwitcher->setPopupMode(QToolButton::InstantPopup);
    m_saveSwitcher->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_saveSwitcher->setCursor(Qt::PointingHandCursor);
    m_saveSwitcher->setToolTip(tr("Switch save (Ctrl+O)"));
    auto *saveMenu = new QMenu(m_saveSwitcher);
    connect(saveMenu, &QMenu::aboutToShow, this, [this, saveMenu] { fillSaveMenu(saveMenu); });
    m_saveSwitcher->setMenu(saveMenu);
    layout->addWidget(m_saveSwitcher);
    layout->addSpacing(2);

    // Club / national management as a two-way switch.
    auto *segmented = new QFrame(sidebar);
    segmented->setObjectName(QStringLiteral("segmented"));
    auto *segLayout = new QHBoxLayout(segmented);
    segLayout->setContentsMargins(3, 3, 3, 3);
    segLayout->setSpacing(3);
    m_modeGroup = new QButtonGroup(this);
    m_modeGroup->setExclusive(true);
    for (const auto &[id, label] : {std::pair{0, tr("Club")}, std::pair{1, tr("National Team")}}) {
        auto *button = new QPushButton(label, segmented);
        button->setObjectName(QStringLiteral("segmentButton"));
        button->setCheckable(true);
        button->setChecked(id == 0);
        button->setCursor(Qt::PointingHandCursor);
        button->setFocusPolicy(Qt::NoFocus);
        m_modeGroup->addButton(button, id);
        segLayout->addWidget(button, 1);
    }
    layout->addWidget(segmented);
    connect(m_modeGroup, &QButtonGroup::idClicked, this, [this](int id) {
        if ((id == 1) == m_context.nationalUiMode())
            return;
        // Pages shared between both modes (Taktik-Explorer, Profil, …) scope
        // their pools by this flag; the menu decides which pages are shown.
        m_context.setNationalUiMode(id == 1);
        rebuildMenu(); // navigates to the mode's first page (a history step)
        updateHeader();
    });

    m_menu = new QListWidget(sidebar);
    m_menu->setCursor(Qt::PointingHandCursor);
    m_menu->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_menu->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_menu->setIconSize(QSize(18, 18));
    layout->addWidget(m_menu, 1);
    connect(m_menu, &QListWidget::currentItemChanged, this,
            [this](QListWidgetItem *current, QListWidgetItem *) {
                // m_stack does not exist yet while the constructor builds the
                // sidebar (rebuildMenu selects the first row).
                if (!current || !m_stack)
                    return;
                const QString groupId = current->data(Qt::UserRole).toString();
                if (!groupId.isEmpty())
                    navigateToGroup(groupId);
            });

    auto *foot = new QHBoxLayout;
    foot->setSpacing(4);
    auto *themeButton = new QToolButton(sidebar);
    themeButton->setObjectName(QStringLiteral("sidebarIconButton"));
    themeButton->setToolTip(tr("Toggle day/night"));
    themeButton->setCursor(Qt::PointingHandCursor);
    themeButton->setFocusPolicy(Qt::NoFocus);
    themeButton->setIconSize(QSize(18, 18));
    connect(themeButton, &QToolButton::clicked, this, [this] { m_theme.toggle(); });
    foot->addWidget(themeButton);

    // Quiet author/version credit at the foot of the sidebar; opens Help → About.
    auto *credit = new QToolButton(sidebar);
    credit->setObjectName(QStringLiteral("creditButton"));
    credit->setText(tr("v%1 · ElectroHugin").arg(appVersion()));
    credit->setToolTip(tr("About %1").arg(appName()));
    credit->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    credit->setIconSize(QSize(16, 16));
    credit->setCursor(Qt::PointingHandCursor);
    credit->setFocusPolicy(Qt::NoFocus);
    const auto tintCredit = [this, credit] {
        QColor muted = m_theme.text();
        muted.setAlphaF(0.60);
        credit->setIcon(AboutDialog::brandMark(muted, 16, devicePixelRatioF()));
    };
    const auto tintIcons = [this, themeButton, tintCredit] {
        tintCredit();
        QColor muted = m_theme.text();
        muted.setAlphaF(0.70);
        themeButton->setIcon(LineIcons::icon(QStringLiteral("moon"), muted, 18,
                                             devicePixelRatioF()));
        updateMenuIcons();
    };
    tintIcons();
    connect(&m_theme, &ThemeManager::themeChanged, this, tintIcons);
    connect(credit, &QToolButton::clicked, this, &MainWindow::showAbout);
    foot->addStretch(1);
    foot->addWidget(credit);
    layout->addLayout(foot);

    rebuildMenu();
}

void MainWindow::rebuildMenu(bool selectFirst)
{
    const bool national = m_context.nationalUiMode();

    m_menu->blockSignals(true);
    m_menu->clear();

    const auto addSection = [this](const QString &heading) {
        // Sentence case, no tracking: a quiet label, not a shouted one.
        const QString text = heading.left(1).toUpper() + heading.mid(1).toLower();
        auto *item = new QListWidgetItem(text, m_menu);
        item->setFlags(Qt::NoItemFlags);
        QFont font = item->font();
        font.setWeight(QFont::DemiBold);
        font.setPointSizeF(font.pointSizeF() * 0.88);
        item->setFont(font);
    };
    m_sidebarCustomRoles = fmDataVersion(m_context.fmVersionId()).customRoles;
    m_sidebar = Navigation::sidebar(national, m_sidebarCustomRoles);
    for (const Navigation::Section &section : std::as_const(m_sidebar)) {
        addSection(section.heading);
        for (const Navigation::Group &group : section.groups) {
            auto *item = new QListWidgetItem(group.label, m_menu);
            item->setData(Qt::UserRole, group.id);
            item->setData(Qt::UserRole + 1, LineIcons::forGroup(group.id));
        }
    }

    updateMenuIcons();
    m_menu->blockSignals(false);
    if (selectFirst)
        m_menu->setCurrentRow(1); // first real entry below the section header
}

void MainWindow::buildMenuBar()
{
    // Language selection (German available in the menu) and Help → About.
    // Switching is restart-based: the whole UI (including statically initialized
    // navigation labels) is built once with the translator already installed.
    auto *fileMenu = menuBar()->addMenu(tr("&File"));
    auto *newSaveAction = fileMenu->addAction(tr("New save …"), this, &MainWindow::newSave);
    newSaveAction->setShortcut(QKeySequence::New);
    auto *switchAction =
        fileMenu->addAction(tr("Switch save …"), this, &MainWindow::switchSave);
    switchAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_O));
    fileMenu->addSeparator();
    auto *importAction =
        fileMenu->addAction(tr("Import player data …"), this, [this] { importExport({}); });
    importAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_I));
    fileMenu->addSeparator();
    auto *quitAction = fileMenu->addAction(tr("Quit"), this, &QWidget::close);
    quitAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Q));
    quitAction->setMenuRole(QAction::QuitRole);

    auto *languageMenu = menuBar()->addMenu(tr("&Language"));
    auto *group = new QActionGroup(this);
    group->setExclusive(true);

    const QString current = m_context.paths().language();
    for (const AppPaths::UiLanguage &option : AppPaths::uiLanguages()) {
        auto *action = languageMenu->addAction(option.label);
        action->setCheckable(true);
        action->setChecked(option.code == current
                           || (option.code == QLatin1String("en") && current.isEmpty()));
        group->addAction(action);
        connect(action, &QAction::triggered, this,
                [this, code = option.code] { changeLanguage(code); });
    }

    // Display currency, independent of the language (which only preselects it).
    languageMenu->addSeparator();
    auto *currencyMenu = languageMenu->addMenu(tr("Currency"));
    auto *currencyGroup = new QActionGroup(this);
    currencyGroup->setExclusive(true);
    const QString chosen = m_context.paths().currency();
    auto *automatic = currencyMenu->addAction(
        tr("Matching the language: %1").arg(Currency::label(Currency::defaultFor(current))));
    automatic->setCheckable(true);
    automatic->setChecked(chosen.isEmpty());
    currencyGroup->addAction(automatic);
    connect(automatic, &QAction::triggered, this, [this] { changeCurrency(QString()); });
    currencyMenu->addSeparator();
    for (const QString &code : Currency::codes()) {
        auto *action = currencyMenu->addAction(Currency::label(code));
        action->setCheckable(true);
        action->setChecked(chosen == code);
        currencyGroup->addAction(action);
        connect(action, &QAction::triggered, this, [this, code] { changeCurrency(code); });
    }

    auto *helpMenu = menuBar()->addMenu(tr("&Help"));
    helpMenu->addAction(tr("Welcome assistant …"), this, &MainWindow::showWelcome);
    helpMenu->addAction(tr("What's new …"), this, [this] {
        WhatsNewDialog dialog(WhatsNewDialog::notes(m_context.paths().language(), QString(),
                                                    appVersion()),
                              m_context.paths(), /*withOptOut*/ false, this);
        dialog.exec();
    });
    auto *about = helpMenu->addAction(tr("About %1…").arg(appName()));
    about->setMenuRole(QAction::AboutRole);
    connect(about, &QAction::triggered, this, &MainWindow::showAbout);
}

void MainWindow::showAbout()
{
    AboutDialog dialog(m_theme, this);
    dialog.exec();
}

void MainWindow::changeLanguage(const QString &language)
{
    if (language == m_context.paths().language())
        return;
    m_context.paths().setLanguage(language);

    const auto answer = QMessageBox::question(
        this, tr("Language"),
        tr("The language will change after a restart. Restart now?"),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);
    if (answer != QMessageBox::Yes)
        return;

    // The window geometry is persisted in closeEvent so the new instance restores it.
    StartScreen::relaunchApplication();
}

void MainWindow::changeCurrency(const QString &code)
{
    if (code == m_context.paths().currency())
        return;
    m_context.paths().setCurrency(code);

    const auto answer = QMessageBox::question(
        this, tr("Currency"),
        tr("Amounts are shown in the new currency after a restart. Restart now?"),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);
    if (answer != QMessageBox::Yes)
        return;
    StartScreen::relaunchApplication();
}

PageBase *MainWindow::createPage(const QString &pageId)
{
    if (pageId == QLatin1String("dashboard"))
        return new DashboardPage(m_context, m_theme, this);
    if (pageId == QLatin1String("assign_roles"))
        return new AssignRolesPage(m_context, this);
    if (pageId == QLatin1String("role_analysis"))
        return new RoleAnalysisPage(m_context, this);
    if (pageId == QLatin1String("squad_matrix"))
        return new SquadMatrixPage(m_context, this);
    if (pageId == QLatin1String("transfers"))
        return new TransfersPage(m_context, this);
    if (pageId == QLatin1String("player_profile"))
        return new PlayerProfilePage(m_context, m_theme, this);
    if (pageId == QLatin1String("player_comparison"))
        return new PlayerComparisonPage(m_context, m_theme, this);
    if (pageId == QLatin1String("dwrs_development"))
        return new DwrsProgressPage(m_context, m_theme, this);
    if (pageId == QLatin1String("edit_player"))
        return new EditPlayerPage(m_context, this);
    if (pageId == QLatin1String("best_xi"))
        return new BestXiPage(m_context, m_theme, this);
    if (pageId == QLatin1String("tactic_explorer"))
        return new TacticExplorerPage(m_context, this);
    if (pageId == QLatin1String("national_dashboard"))
        return new NationalDashboardPage(m_context, m_theme, this);
    if (pageId == QLatin1String("national_squad_selection"))
        return new NationalSquadSelectionPage(m_context, this);
    if (pageId == QLatin1String("national_callup"))
        return new NationalCallupPage(m_context, this);
    if (pageId == QLatin1String("training_plan"))
        return new TrainingPlanPage(m_context, this);
    if (pageId == QLatin1String("registration"))
        return new RegistrationPage(m_context, this);
    if (pageId == QLatin1String("national_squad_matrix"))
        return new NationalSquadMatrixPage(m_context, this);
    if (pageId == QLatin1String("national_best_xi"))
        return new NationalBestXiPage(m_context, m_theme, this);
    if (pageId == QLatin1String("new_role"))
        return new NewRolePage(m_context, this);
    if (pageId == QLatin1String("new_tactic"))
        return new NewTacticPage(m_context, m_theme, this);
    if (pageId == QLatin1String("settings")) {
        auto *page = new SettingsPage(m_context, m_theme, this);
        connect(page, &SettingsPage::recalcRequested, this, &MainWindow::startDwrsRecalc);
        return page;
    }

    // Defensive guard: every menu page above is wired, so this is only reached
    // for an unknown/misspelled page id. Show a neutral placeholder instead of
    // returning nullptr (which navigateTo would dereference).
    QString label = pageId;
    if (const Navigation::Group *group = Navigation::findGroup(m_sidebar, pageId))
        label = group->label;
    return new PlaceholderPage(m_context, label, this);
}

void MainWindow::releaseAllStoreRows()
{
    // The visible page too: its pointers dangle once the store is replaced,
    // and its refresh() may touch them before setting new rows (the Squad
    // Matrix reset its columns first and the view re-sorted the old rows:
    // crash when switching away from a large save on that page).
    for (PageBase *page : std::as_const(m_pages))
        page->releaseStoreRows();
    m_seenStoreGeneration = m_context.storeGeneration();
}

void MainWindow::navigateTo(const QString &pageId)
{
    if (auto *current = qobject_cast<PageBase *>(m_stack->currentWidget());
        current && Navigation::hostPage(pageId) != Navigation::hostPage(m_currentPageId)
        && !current->confirmLeave()) {
        selectMenuEntry(m_currentPageId);
        updateTabBar(m_currentPageId);
        return;
    }
    // Remember what the page being left shows (e.g. the profile's player) so
    // Back returns to exactly that — unless the history itself is navigating.
    if (!m_restoringHistory)
        captureHistoryState();

    const QString hostId = Navigation::hostPage(pageId);
    PageBase *page = m_pages.value(hostId);
    if (!page) {
        page = createPage(hostId);
        m_pages.insert(hostId, page);
        m_stack->addWidget(page);
    }
    ++m_navigationCount;
    page->showSection(pageId);
    m_stack->setCurrentWidget(page);
    m_currentPageId = pageId;
    if (const Navigation::Group *group = Navigation::findGroup(m_sidebar, pageId))
        m_groupTabs.insert(group->id, pageId);

    // Keep sidebar and tabs in sync (e.g. jump from the player search).
    selectMenuEntry(pageId);
    updateTabBar(pageId);
    updateBreadcrumb(pageId);

    page->refresh();

    if (!m_restoringHistory)
        pushHistory(pageId, page);
    updateNavButtons();
}

void MainWindow::selectMenuEntry(const QString &pageId)
{
    const Navigation::Group *group = Navigation::findGroup(m_sidebar, pageId);
    const QString groupId = group ? group->id : QString();
    if (m_menu->currentItem() && m_menu->currentItem()->data(Qt::UserRole).toString() == groupId)
        return;
    int row = -1; // a page outside this mode's sidebar highlights nothing
    for (int i = 0; i < m_menu->count() && group; ++i) {
        if (m_menu->item(i)->data(Qt::UserRole).toString() == groupId) {
            row = i;
            break;
        }
    }
    m_menu->blockSignals(true);
    m_menu->setCurrentRow(row);
    m_menu->blockSignals(false);
}

void MainWindow::updateTabBar(const QString &pageId)
{
    const Navigation::Group *group = Navigation::findGroup(m_sidebar, pageId);
    const bool tabbed = group && group->tabs.size() > 1;
    m_updatingTabs = true;
    while (m_tabBar->count() > 0)
        m_tabBar->removeTab(0);
    if (tabbed) {
        for (const Navigation::Tab &tab : group->tabs) {
            // "&" would mark a shortcut letter ("Startelf & B-Team").
            QString label = tab.label;
            const int index = m_tabBar->addTab(label.replace(QLatin1Char('&'), QStringLiteral("&&")));
            m_tabBar->setTabData(index, tab.pageId);
            if (tab.pageId == pageId)
                m_tabBar->setCurrentIndex(index);
        }
    }
    m_updatingTabs = false;
    m_tabStrip->setVisible(tabbed);
}

void MainWindow::navigateToGroup(const QString &groupId)
{
    for (const Navigation::Section &section : std::as_const(m_sidebar)) {
        for (const Navigation::Group &group : section.groups) {
            if (group.id != groupId || group.tabs.isEmpty())
                continue;
            const QString last = m_groupTabs.value(groupId);
            for (const Navigation::Tab &tab : group.tabs) {
                if (tab.pageId == last) {
                    navigateTo(last);
                    return;
                }
            }
            navigateTo(group.tabs.first().pageId);
            return;
        }
    }
}

void MainWindow::captureHistoryState()
{
    if (m_historyIndex < 0 || m_historyIndex >= m_history.size())
        return;
    HistoryEntry &entry = m_history[m_historyIndex];
    auto *current = qobject_cast<PageBase *>(m_stack->currentWidget());
    if (current && entry.pageId == m_currentPageId)
        entry.state = current->historyState();
}

void MainWindow::pushHistory(const QString &pageId, PageBase *page)
{
    const HistoryEntry entry{pageId, m_context.nationalUiMode(), page->historyState()};
    if (m_historyIndex >= 0) {
        const HistoryEntry &current = m_history[m_historyIndex];
        if (current.pageId == entry.pageId && current.national == entry.national
            && current.state == entry.state) {
            return; // same place again (e.g. the active menu entry re-clicked)
        }
    }
    // A new step discards the forward branch, like a browser.
    while (m_history.size() > m_historyIndex + 1)
        m_history.removeLast();
    m_history.append(entry);
    constexpr int kMaxHistory = 100;
    while (m_history.size() > kMaxHistory)
        m_history.removeFirst();
    m_historyIndex = static_cast<int>(m_history.size()) - 1;
}

void MainWindow::resetHistory()
{
    m_history.clear();
    m_historyIndex = -1;
    if (auto *current = qobject_cast<PageBase *>(m_stack->currentWidget()))
        pushHistory(m_currentPageId, current);
    updateNavButtons();
}

void MainWindow::goToHistory(int index)
{
    if (index < 0 || index >= m_history.size() || index == m_historyIndex)
        return;
    captureHistoryState(); // keep the state of the step being left
    const HistoryEntry entry = m_history[index];
    m_historyIndex = index;

    m_restoringHistory = true;
    // The step may belong to the other management mode: switch the sidebar
    // without letting the mode switch navigate on its own.
    if (entry.national != m_context.nationalUiMode()) {
        m_modeGroup->button(entry.national ? 1 : 0)->setChecked(true);
        m_context.setNationalUiMode(entry.national);
        rebuildMenu(/*selectFirst*/ false);
        updateHeader();
    }
    if (PageBase *page = m_pages.value(Navigation::hostPage(entry.pageId)))
        page->restoreHistoryState(entry.state);
    navigateTo(entry.pageId);
    m_restoringHistory = false;
    updateNavButtons();
}

void MainWindow::goBack()
{
    goToHistory(m_historyIndex - 1);
}

void MainWindow::goForward()
{
    goToHistory(m_historyIndex + 1);
}

void MainWindow::goHome()
{
    navigateTo(m_context.nationalUiMode() ? QStringLiteral("national_dashboard")
                                          : QStringLiteral("dashboard"));
}

void MainWindow::updateNavButtons()
{
    if (!m_backButton)
        return;
    m_backButton->setEnabled(m_historyIndex > 0);
    m_forwardButton->setEnabled(m_historyIndex >= 0 && m_historyIndex < m_history.size() - 1);
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    // Mouse side buttons (back/forward) like in a browser — anywhere inside
    // this window, but never while a modal dialog is up.
    if (event->type() == QEvent::MouseButtonPress && watched->isWidgetType()
        && !QApplication::activeModalWidget()) {
        auto *widget = static_cast<QWidget *>(watched);
        const auto button = static_cast<QMouseEvent *>(event)->button();
        if (widget->window() == this
            && (button == Qt::BackButton || button == Qt::ForwardButton)) {
            if (button == Qt::BackButton)
                goBack();
            else
                goForward();
            return true;
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::startDwrsRecalc()
{
    // Never stack a full recalc on top of another background job (import,
    // partial recalc) — both would append to the same rating tables.
    if (m_recalcWatcher.isRunning() || m_context.hasRunningBackgroundTask())
        return;

    m_recalcDialog = new BusyProgressDialog(tr("Recalculating DWRS ratings…"), this);

    // Snapshot everything the worker needs; it opens its own DB connection.
    const QString dbFile = m_context.database().filePath();
    std::vector<Player> players = m_context.store().players();
    const QStringList validRoles = m_context.definitions().validRoles();
    // The worker owns its copy of the immutable snapshot: a profile switch
    // meanwhile cannot change what it computes (it is re-run afterwards).
    const std::shared_ptr<const RatingSnapshot> snapshot = m_context.ratingSnapshot();
    if (!snapshot)
        return;
    m_recalcBasis = snapshot->cacheKey();
    const QDate gameDate = m_context.database().lastGameDate();

    const QFuture<RatingsUpdater::Result> future = QtConcurrent::run(
        [dbFile, players = std::move(players), snapshot, validRoles, gameDate,
         dialogGuard = QPointer<BusyProgressDialog>(m_recalcDialog)] {
            Database db(Database::uniqueConnectionName(QStringLiteral("recalc_worker")));
            if (!db.open(dbFile)) {
                RatingsUpdater::Result result;
                result.error = db.errorString();
                return result;
            }
            return RatingsUpdater::updateDwrsRatings(
                db, players, *snapshot, validRoles, {},
                [dialogGuard](int current, int total) {
                    const int percent = total > 0 ? current * 100 / total : 0;
                    const bool saving = RatingsUpdater::savingPhase(current, total);
                    QMetaObject::invokeMethod(
                        qApp,
                        [dialogGuard, percent, saving] {
                            if (!dialogGuard)
                                return;
                            dialogGuard->setValue(percent);
                            // Writing to the database follows the last role.
                            if (saving)
                                dialogGuard->setLabelText(QCoreApplication::translate("MainWindow", "Saving ratings …"));
                        },
                        Qt::QueuedConnection);
                },
                RatingsOrigin::Recalc, gameDate);
        });
    m_context.registerBackgroundTask(QFuture<void>(future));
    m_recalcWatcher.setFuture(future);
}

void MainWindow::updateHeader()
{
    // Crest (or the national flag in national mode); without one the header
    // shows a monogram badge. AppContext::headerCrest() is the single source.
    QPixmap crest;
    crest.loadFromData(m_context.headerCrest());

    QString title;
    QString subtitle;
    if (m_context.nationalUiMode()) {
        const QString name = m_context.nationalTeamName();
        title = name.isEmpty() ? tr("National Team") : name;
        subtitle = m_context.nationalTeamCode();
    } else {
        const QString fullName =
            m_context.database().setting(QStringLiteral("full_club_name"));
        title = !fullName.isEmpty() ? fullName
                                    : (!m_context.userClub().isEmpty() ? m_context.userClub()
                                                                       : tr("FM Dashboard"));
        subtitle = m_context.database().setting(QStringLiteral("stadium_name"));
    }
    m_headerBar->setIdentity(crest, title, subtitle);
}

void MainWindow::updateMenuIcons()
{
    if (!m_menu)
        return;
    QColor color = m_theme.text();
    color.setAlphaF(0.80);
    for (int i = 0; i < m_menu->count(); ++i) {
        QListWidgetItem *item = m_menu->item(i);
        const QString name = item->data(Qt::UserRole + 1).toString();
        if (!name.isEmpty())
            item->setIcon(LineIcons::icon(name, color, 18, devicePixelRatioF()));
    }
}

void MainWindow::updateBreadcrumb(const QString &pageId)
{
    QString text;
    if (const Navigation::Group *group = Navigation::findGroup(m_sidebar, pageId)) {
        text = group->label;
        if (group->tabs.size() > 1) {
            for (const Navigation::Tab &tab : group->tabs) {
                if (tab.pageId == pageId)
                    text += QStringLiteral("  ›  ") + tab.label;
            }
        }
    }
    m_breadcrumb->setText(text.isEmpty() ? QString() : QStringLiteral("›  ") + text);
}

void MainWindow::showNotice(const QString &text, const QString &actionLabel,
                            std::function<void()> action)
{
    m_noticeText->setText(text);
    m_noticeAction->setText(actionLabel);
    m_noticeAction->setVisible(!actionLabel.isEmpty());
    m_noticeCallback = std::move(action);
    m_noticeBar->show();
}

void MainWindow::runStartupUpdateStep()
{
    if (ScreenshotTour::requested())
        return;
    // Wait until nothing else asks the user something.
    if (m_welcomeOpen || m_welcomeTimer.isActive() || QApplication::activeModalWidget()
        || !isVisible()) {
        m_updateTimer.start();
        return;
    }
    if (m_pendingUpdate) {
        showUpdateNotice();
        return;
    }
    AppPaths &paths = m_context.paths();
    if (!m_whatsNewChecked) {
        // First start of a newer version: its changes once, in the UI language.
        m_whatsNewChecked = true;
        WhatsNewDialog::showAfterUpdate(paths, paths.language(), this);
    }
    if (!paths.updateQuestionAnswered())
        UpdateDialog::askForConsent(paths, this);
    if (!paths.updateCheckEnabled() || m_updateChecker)
        return; // off (the app stays offline), or already checked this session

    m_updateChecker = new UpdateChecker(paths, this);
    connect(m_updateChecker, &UpdateChecker::finished, this,
            [this](const UpdateChecker::Result &result) {
                // At startup only a newer version is worth a word; no network or
                // an up-to-date app stay silent.
                if (result.outcome != UpdateChecker::Outcome::NewVersion
                    || result.release.version == m_context.paths().skippedUpdateVersion())
                    return;
                m_pendingUpdate = result.release;
                showUpdateNotice();
            });
    m_updateChecker->check();
}

void MainWindow::showUpdateNotice()
{
    if (!m_pendingUpdate)
        return;
    // The hint bar holds one hint; another one (e.g. outdated ratings) first.
    if (m_noticeBar->isVisible() || QApplication::activeModalWidget()) {
        m_updateTimer.start();
        return;
    }
    const ReleaseInfo release = *m_pendingUpdate;
    m_pendingUpdate.reset();
    showNotice(release.preRelease ? tr("Test version %1 is available.").arg(release.version)
                                  : tr("Version %1 is available.").arg(release.version),
               tr("What's new"), [this, release] {
                   UpdateDialog dialog(release, m_context.paths(), this);
                   dialog.exec();
               });
}

void MainWindow::showToast(const QString &text)
{
    m_toast->setText(text);
    m_toast->adjustSize();
    const QWidget *area = centralWidget();
    m_toast->move(area->width() - m_toast->width() - 24, area->height() - m_toast->height() - 24);
    m_toast->raise();
    m_toast->show();
    m_toastTimer.start(5000);
}

void MainWindow::rebuildSearchModel()
{
    const auto &players = m_context.store().players();
    m_searchKeys.clear();
    m_searchKeys.reserve(players.size());
    for (const Player &player : players)
        m_searchKeys.append(foldForSearch(player.name + QLatin1Char(' ') + player.club));
    m_searchModelDirty = false;
}

void MainWindow::openPalette()
{
    if (QApplication::activeModalWidget())
        return;
    QList<CommandPalette::Entry> entries;
    QColor color = m_theme.text();
    color.setAlphaF(0.75);
    const qreal dpr = devicePixelRatioF();

    // Pages of both modes; switching mode where needed.
    QSet<QString> seen;
    for (const bool national : {m_context.nationalUiMode(), !m_context.nationalUiMode()}) {
        for (const Navigation::Section &section : Navigation::sidebar(
                 national, fmDataVersion(m_context.fmVersionId()).customRoles)) {
            for (const Navigation::Group &group : section.groups) {
                for (const Navigation::Tab &tab : group.tabs) {
                    if (seen.contains(tab.pageId))
                        continue;
                    seen.insert(tab.pageId);
                    const QString title =
                        group.tabs.size() > 1 ? tab.label : group.label;
                    QString detail = group.tabs.size() > 1 ? group.label : QString();
                    if (national != m_context.nationalUiMode())
                        detail = national ? tr("National Team") : tr("Club");
                    entries.append({tr("Pages"),
                                    LineIcons::icon(LineIcons::forGroup(group.id), color, 18, dpr),
                                    title, detail,
                                    foldForSearch(title + QLatin1Char(' ') + group.label + QLatin1Char(' ')
                                                  + tab.keywords),
                                    [this, national, pageId = tab.pageId] {
                                        if (national != m_context.nationalUiMode()) {
                                            m_modeGroup->button(national ? 1 : 0)->setChecked(true);
                                            m_context.setNationalUiMode(national);
                                            rebuildMenu(/*selectFirst*/ false);
                                            updateHeader();
                                        }
                                        navigateTo(pageId);
                                    }});
                }
            }
        }
    }
    const auto action = [&](const QString &icon, const QString &title, const QString &shortcut,
                            std::function<void()> run) {
        entries.append({tr("Actions"), LineIcons::icon(icon, color, 18, dpr), title, shortcut,
                        foldForSearch(title), std::move(run)});
    };
    action(QStringLiteral("upload"), tr("Import player data …"), tr("Ctrl+I"),
           [this] { importExport({}); });
    action(QStringLiteral("folder"), tr("Switch save …"), tr("Ctrl+O"),
           [this] { switchSave(); });
    action(QStringLiteral("plus"), tr("New save …"), tr("Ctrl+N"), [this] { newSave(); });
    action(QStringLiteral("trend"), tr("Recalculate DWRS"), {}, [this] { startDwrsRecalc(); });
    action(QStringLiteral("moon"), tr("Toggle day/night"), {}, [this] { m_theme.toggle(); });
    m_palette->setEntries(std::move(entries));

    m_palette->setPlayerSearch([this, color, dpr](const QString &query) {
        if (m_searchModelDirty)
            rebuildSearchModel();
        QList<CommandPalette::Entry> found;
        const auto &players = m_context.store().players();
        const QIcon icon = LineIcons::icon(QStringLiteral("person"), color, 18, dpr);
        // Name starts with the query first, then anywhere.
        for (const bool prefixPass : {true, false}) {
            for (qsizetype i = 0; i < m_searchKeys.size() && found.size() < 8; ++i) {
                const bool prefix = m_searchKeys.at(i).startsWith(query);
                if (prefix != prefixPass || (!prefix && !m_searchKeys.at(i).contains(query)))
                    continue;
                const Player &player = players.at(static_cast<size_t>(i));
                found.append({tr("Players"), icon, player.name,
                              QStringLiteral("%1 · %2").arg(player.club, GameTerms::positions(player.positionRaw)), {},
                              [this, uid = player.uid] {
                                  m_context.setPendingProfileUid(uid);
                                  navigateTo(QStringLiteral("player_profile"));
                              }});
            }
        }
        return found;
    });
    m_palette->popup();
}

void MainWindow::updateDbLabel()
{
    const SaveInfo save = SaveLibrary::current(m_context);
    m_saveSwitcher->setIcon(QIcon(SaveLibrary::crest(save, 32, devicePixelRatioF())));
    m_saveSwitcher->setText(QStringLiteral("%1\n%2 · %3")
                                .arg(save.name, SaveLibrary::shortVersionLabel(save.fmVersionId),
                                     tr("%1 players").arg(QLocale().toString(save.playerCount))));
}

void MainWindow::fillSaveMenu(QMenu *menu)
{
    menu->clear();
    const QList<SaveInfo> saves = SaveLibrary::scan(m_context);
    int shown = 0;
    for (const SaveInfo &save : saves) {
        if (save.name == m_context.currentDbName())
            continue;
        if (shown == 0)
            menu->addSection(tr("Recently used"));
        QAction *action = menu->addAction(
            QIcon(SaveLibrary::crest(save, 20, devicePixelRatioF())),
            QStringLiteral("%1  ·  %2").arg(save.name,
                                            SaveLibrary::shortVersionLabel(save.fmVersionId)));
        connect(action, &QAction::triggered, this, [this, name = save.name] {
            QString error;
            if (!m_context.openDatabase(name, &error))
                QMessageBox::critical(this, tr("Open save"), error);
        });
        if (++shown == 5)
            break;
    }
    if (shown > 0)
        menu->addSeparator();
    menu->addAction(tr("All saves …"), this, &MainWindow::switchSave);
    menu->addAction(tr("New save …"), this, &MainWindow::newSave);
}

void MainWindow::newSave()
{
    NewSaveWizard wizard(m_context, this);
    wizard.exec();
}

void MainWindow::maybeShowWelcome()
{
    if (m_welcomeOpen || ScreenshotTour::requested() || !WelcomeWizard::shouldOffer(m_context)
        || m_welcomeLater.contains(m_context.currentDbName()))
        return;
    // An import result, the new-save assistant or a busy dialog comes first:
    // try again once nothing modal is open any more.
    if (QApplication::activeModalWidget() || !isVisible()) {
        if (!m_welcomeTimer.isActive())
            m_welcomeTimer.start();
        return;
    }
    showWelcome();
}

void MainWindow::showWelcome()
{
    if (m_welcomeOpen || !m_context.hasDatabase())
        return;
    m_welcomeOpen = true;
    m_welcomeTimer.stop();
    const QString dbName = m_context.currentDbName();
    WelcomeWizard wizard(m_context, m_theme, this);
    // Closed with the window button: ask again the next time this save opens.
    if (wizard.exec() != QDialog::Accepted && !m_welcomeLater.contains(dbName))
        m_welcomeLater.append(dbName);
    m_welcomeOpen = false;
}

void MainWindow::switchSave()
{
    StartScreen screen(m_context, m_theme, StartScreen::Mode::Switch, this);
    screen.exec();
}

void MainWindow::importExport(QString filePath)
{
    if (filePath.isEmpty()) {
        // Versions that read saves offer the save first; exports still work.
        const QString versionId = m_context.fmVersionId();
        const bool saves = fmDataVersion(versionId).importFormats.contains(QStringLiteral("fm"));
        filePath = saves
            ? QFileDialog::getOpenFileName(
                  this, tr("Choose save"), AppConfig::defaultSavesDir(versionId),
                  tr("Saves (*.fm);;Player lists (*.csv *.html *.htm);;All files (*)"))
            : QFileDialog::getOpenFileName(
                  this, tr("Choose an FM export or FM27 save"), m_context.htmlExportDir(),
                  tr("FM exports and FM27 saves (*.html *.htm *.csv *.fm);;All files (*)"));
        if (filePath.isEmpty())
            return;
    }
    // The import (with its options) lives on the mode's overview page.
    const bool national = m_context.nationalUiMode();
    navigateTo(national ? QStringLiteral("national_dashboard") : QStringLiteral("dashboard"));
    if (national) {
        if (auto *page = qobject_cast<NationalDashboardPage *>(m_pages.value(
                QStringLiteral("national_dashboard"))))
            page->prepareImport(filePath);
    } else if (auto *page = qobject_cast<DashboardPage *>(m_pages.value(QStringLiteral("dashboard")))) {
        page->prepareImport(filePath);
    }
}

void MainWindow::dragEnterEvent(QDragEnterEvent *event)
{
    if (!DropZone::importableFileFrom(event->mimeData()).isEmpty())
        event->acceptProposedAction();
}

void MainWindow::dropEvent(QDropEvent *event)
{
    const QString path = DropZone::importableFileFrom(event->mimeData());
    if (path.isEmpty())
        return;
    event->acceptProposedAction();
    importExport(path);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    // Background jobs (import, recalcs) still hold pointers into AppContext (the
    // engine, the definitions). Let every one of them finish before teardown.
    m_context.waitForBackgroundTasks();
    m_context.paths().setWindowGeometry(saveGeometry());
    QMainWindow::closeEvent(event);
}

} // namespace fm
