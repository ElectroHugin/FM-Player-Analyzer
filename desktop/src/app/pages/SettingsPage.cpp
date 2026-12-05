#include "SettingsPage.h"
#include "PageHelpers.h"
#include "../widgets/DwrsColorSchemeEditor.h"
#include <QUuid>
#include "../widgets/RatingProfileEditor.h"
#include "core/DwrsDisplay.h"
#include "../RatingProfileDefaults.h"
#include "core/GameLanguage.h"
#include "core/ImportHistory.h"

#include "../AppContext.h"
#include "../MigrationWizard.h"
#include "../NewSaveWizard.h"
#include "../UpdateChecker.h"
#include "../UpdateDialog.h"
#include "core/Version.h"
#include "../theming/ThemeManager.h"
#include "../theming/ThemePresets.h"
#include "core/Constants.h"
#include "core/Utils.h"
#include "core/ProfileStore.h"
#include "core/SideSwitch.h"
#include <QJsonDocument>
#include <QTableWidget>
#include <QHeaderView>

#include <QBuffer>
#include <QCheckBox>
#include <QDateEdit>
#include <QColorDialog>
#include <QComboBox>
#include <QStandardItemModel>
#include <QDesktopServices>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QDoubleSpinBox>
#include <QFile>
#include <QFileDialog>
#include "../widgets/TrainingProfileEditor.h"
#include "core/GameTerms.h"
#include "core/Fm27SaveImport.h"
#include <QStandardPaths>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QFileInfo>
#include <QLocale>
#include <QPixmap>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QSet>
#include <QPushButton>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QCoreApplication>
#include <QGridLayout>
#include <QListWidget>
#include <QStackedWidget>
#include <QToolButton>
#include <QUrl>
#include <QVBoxLayout>

#include <algorithm>

namespace fm {

namespace {

// An image as PNG bytes for the save's profile (large pictures are scaled
// down: the header shows them at 34 px, the start screen at 64 px).
QByteArray pngBytes(QPixmap pixmap)
{
    if (pixmap.width() > 512 || pixmap.height() > 512)
        pixmap = pixmap.scaled(512, 512, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QByteArray bytes;
    QBuffer buffer(&bytes);
    buffer.open(QIODevice::WriteOnly);
    pixmap.save(&buffer, "PNG");
    return bytes;
}

const QStringList &weightCategoryOrder()
{
    static const QStringList order = {
        QStringLiteral("Extremely Important"), QStringLiteral("Important"),
        QStringLiteral("Good"), QStringLiteral("Decent"), QStringLiteral("Almost Irrelevant")};
    return order;
}

const QStringList &gkWeightCategoryOrder()
{
    static const QStringList order = {
        QStringLiteral("Top Importance"), QStringLiteral("High Importance"),
        QStringLiteral("Medium Importance"), QStringLiteral("Key"),
        QStringLiteral("Preferable"), QStringLiteral("Other")};
    return order;
}

// Color swatch button style with a readable label on top of the color.
QString colorButtonStyle(const QColor &color)
{
    const QString textColor =
        contrastRatio(color, QColorConstants::White) >= 3.0 ? QStringLiteral("#ffffff")
                                                            : QStringLiteral("#000000");
    return QStringLiteral("background-color:%1; color:%2; border:1px solid rgba(128,128,128,0.5);"
                          " border-radius:6px; padding:5px;")
        .arg(color.name(), textColor);
}

// Fixed control widths, so the fields of a card form one clean column.
constexpr int kFieldWidth = 320;   // combos, names
constexpr int kPathWidth = 280;    // folder and file paths (plus buttons)
constexpr int kShortWidth = 96;    // three-letter codes, ids
constexpr int kNumberWidth = 112;  // spin boxes
constexpr int kLabelWidth = 200;   // label column of a card
constexpr int kSwatchWidth = 136;  // color swatches

template <typename W>
W *sized(W *widget, int width)
{
    widget->setFixedWidth(width);
    return widget;
}

// A card: quiet raised surface with a hairline, title, optional one-line
// subtitle, then the body (usually a form).
QFrame *makeCard(const QString &title, const QString &subtitle, QVBoxLayout **body)
{
    auto *card = new QFrame;
    card->setObjectName(QStringLiteral("settingsCard"));
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(20, 16, 20, 20);
    layout->setSpacing(12);
    if (!title.isEmpty()) {
        auto *head = new QVBoxLayout;
        head->setSpacing(2);
        auto *titleLabel = new QLabel(title, card);
        titleLabel->setObjectName(QStringLiteral("cardTitle"));
        head->addWidget(titleLabel);
        if (!subtitle.isEmpty()) {
            auto *sub = new QLabel(subtitle, card);
            sub->setObjectName(QStringLiteral("kpiCaption"));
            sub->setWordWrap(true);
            head->addWidget(sub);
        }
        layout->addLayout(head);
    }
    *body = layout;
    return card;
}

// Two-column form inside a card: fixed label column, controls at their size.
QFormLayout *makeForm(QVBoxLayout *body, int labelWidth = kLabelWidth)
{
    auto *form = new QFormLayout;
    form->setContentsMargins(0, 0, 0, 0);
    form->setHorizontalSpacing(24);
    form->setVerticalSpacing(12);
    form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    form->setFieldGrowthPolicy(QFormLayout::FieldsStayAtSizeHint);
    form->setRowWrapPolicy(QFormLayout::DontWrapRows);
    form->setProperty("labelWidth", labelWidth);
    body->addLayout(form);
    return form;
}

QLabel *rowLabel(const QString &text, QFormLayout *form)
{
    auto *label = new QLabel(text);
    label->setFixedWidth(form->property("labelWidth").toInt());
    label->setWordWrap(true);
    return label;
}

void addRow(QFormLayout *form, const QString &label, QWidget *field)
{
    form->addRow(rowLabel(label, form), field);
}

void addRow(QFormLayout *form, const QString &label, QLayout *field)
{
    auto *holder = new QWidget;
    field->setContentsMargins(0, 0, 0, 0);
    holder->setLayout(field);
    form->addRow(rowLabel(label, form), holder);
}

QHBoxLayout *hbox(std::initializer_list<QWidget *> widgets, bool stretch = true)
{
    auto *row = new QHBoxLayout;
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(8);
    for (QWidget *w : widgets)
        row->addWidget(w);
    if (stretch)
        row->addStretch(1);
    return row;
}

// A folded explanation: a quiet "Explanation" toggle, the text below it
// only when opened.
QWidget *foldableHint(const QString &text)
{
    auto *box = new QWidget;
    auto *layout = new QVBoxLayout(box);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);
    auto *toggle = new QToolButton(box);
    toggle->setObjectName(QStringLiteral("foldButton"));
    toggle->setText(QCoreApplication::translate("fm::SettingsPage", "Explanation"));
    toggle->setCheckable(true);
    toggle->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    toggle->setArrowType(Qt::RightArrow);
    toggle->setCursor(Qt::PointingHandCursor);
    // The text sits in a row with a stretch: the row hands the label its
    // capped width, so the height for the wrapped text is computed from the
    // width it really gets (a capped label straight in the column was asked
    // for the full card width and could come out one line too short).
    auto *row = new QWidget(box);
    auto *rowLayout = new QHBoxLayout(row);
    rowLayout->setContentsMargins(0, 0, 0, 0);
    auto *body = new QLabel(text, row);
    body->setObjectName(QStringLiteral("kpiCaption"));
    body->setWordWrap(true);
    body->setMaximumWidth(620);
    rowLayout->addWidget(body, 1);
    rowLayout->addStretch(0);
    row->hide();
    layout->addWidget(toggle, 0, Qt::AlignLeft);
    layout->addWidget(row);
    QObject::connect(toggle, &QToolButton::toggled, row, [toggle, row](bool on) {
        toggle->setArrowType(on ? Qt::DownArrow : Qt::RightArrow);
        row->setVisible(on);
        // Let the card and the scrolled page grow with the opened text.
        for (QWidget *w = row->parentWidget(); w; w = w->parentWidget()) {
            if (w->layout())
                w->layout()->invalidate();
            w->updateGeometry();
        }
    });
    return box;
}

// Explanation below the controls of a form (in the field column).
void addHint(QFormLayout *form, const QString &text)
{
    form->addRow(QString(), foldableHint(text));
}

QLabel *caption(const QString &text)
{
    auto *label = new QLabel(text);
    label->setObjectName(QStringLiteral("kpiCaption"));
    label->setWordWrap(true);
    return label;
}

// A page: title, one-line description, then cards; content width capped so
// forms do not drift apart on wide windows.
QWidget *makePage(const QString &title, const QString &subtitle, QVBoxLayout **cards)
{
    auto *content = new QWidget;
    content->setObjectName(QStringLiteral("settingsContent"));
    auto *outer = new QHBoxLayout(content);
    outer->setContentsMargins(32, 24, 32, 32);
    auto *column = new QWidget(content);
    column->setMaximumWidth(860);
    auto *layout = new QVBoxLayout(column);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(16);
    auto *titleLabel = new QLabel(title, column);
    titleLabel->setObjectName(QStringLiteral("settingsPageTitle"));
    layout->addWidget(titleLabel);
    if (!subtitle.isEmpty()) {
        auto *sub = new QLabel(subtitle, column);
        sub->setObjectName(QStringLiteral("kpiCaption"));
        sub->setWordWrap(true);
        layout->addWidget(sub);
    }
    layout->addSpacing(4);
    outer->addWidget(column, 1);
    outer->addStretch(0);
    *cards = layout;

    auto *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidget(content);
    return scroll;
}

void finishPage(QVBoxLayout *cards)
{
    cards->addStretch(1);
}

} // namespace

SettingsPage::SettingsPage(AppContext &context, ThemeManager &theme, QWidget *parent)
    : PageBase(context, parent)
    , m_theme(theme)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    auto *body = new QHBoxLayout;
    body->setContentsMargins(0, 0, 0, 0);
    body->setSpacing(0);

    auto *navPanel = new QFrame(this);
    navPanel->setObjectName(QStringLiteral("settingsNavPanel"));
    navPanel->setFixedWidth(232);
    auto *navLayout = new QVBoxLayout(navPanel);
    navLayout->setContentsMargins(12, 20, 12, 12);
    navLayout->setSpacing(8);
    auto *heading = new QLabel(tr("Settings"), navPanel);
    heading->setObjectName(QStringLiteral("settingsNavTitle"));
    navLayout->addWidget(heading);
    m_nav = new QListWidget(navPanel);
    m_nav->setObjectName(QStringLiteral("settingsNav"));
    m_nav->setFrameShape(QFrame::NoFrame);
    m_nav->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    navLayout->addWidget(m_nav, 1);
    body->addWidget(navPanel);

    m_stack = new QStackedWidget(this);
    body->addWidget(m_stack, 1);
    layout->addLayout(body, 1);

    addSection(tr("Save", "save game"), tr("Club"), "club", buildClubPage());
    addSection(tr("Save", "save game"), tr("National Team"), "national_team", buildNationalPage());
    addSection(tr("Save", "save game"), tr("Squad Registration"), "registration", buildRegistrationPage());
    addSection(tr("Data"), tr("Import"), "import", buildImportPage());
    addSection(tr("Data"), tr("History and data freshness"), "history",
               buildHistoryPage());
    addSection(tr("Data"), tr("Portraits and crests"), "graphics", buildGraphicsPage());
    addSection(tr("Calculation"), tr("DWRS Rating"), "dwrs_weights", buildWeightsPage());
    addSection(tr("Calculation"), tr("Squad and analysis"), "squad_analysis", buildSquadPage());
    addSection(tr("Calculation"), tr("Personalities"), "personalities", buildPersonalityPage());
    addSection(tr("Calculation"), tr("Training"), "training", buildTrainingPage());
    addSection(tr("Program"), tr("Appearance"), "appearance", buildThemePage());
    addSection(tr("Program"), tr("DWRS colours"), "dwrs_colours", buildDwrsColorPage());
    addSection(tr("Program"), tr("Saves"), "saves", buildDatabasePage());

    connect(m_nav, &QListWidget::currentRowChanged, this, [this](int row) {
        const QVariant page = m_nav->item(row) ? m_nav->item(row)->data(Qt::UserRole) : QVariant();
        if (page.isValid())
            m_stack->setCurrentIndex(page.toInt());
    });
    m_nav->setCurrentRow(m_sectionRows.value(QStringLiteral("club")));

    // Footer: what the save button affects, discard and save.
    auto *footer = new QFrame(this);
    footer->setObjectName(QStringLiteral("settingsFooter"));
    auto *footerLayout = new QHBoxLayout(footer);
    footerLayout->setContentsMargins(24, 12, 24, 12);
    footerLayout->setSpacing(8);
    m_footerScope = new QLabel(footer);
    m_footerScope->setObjectName(QStringLiteral("kpiCaption"));
    footerLayout->addWidget(m_footerScope, 1);
    auto *discardButton = new QPushButton(tr("Discard"), footer);
    discardButton->setToolTip(tr("Resets all unsaved changes on this page."));
    auto *saveButton = new QPushButton(tr("Save"), footer);
    saveButton->setDefault(true);
    saveButton->setMinimumWidth(132);
    footerLayout->addWidget(discardButton);
    footerLayout->addWidget(saveButton);
    layout->addWidget(footer);
    connect(saveButton, &QPushButton::clicked, this, &SettingsPage::saveAll);
    connect(discardButton, &QPushButton::clicked, this, &SettingsPage::refresh);

    refresh();
}

void SettingsPage::addSection(const QString &groupTitle, const QString &title,
                              const char *sectionId, QWidget *page)
{
    if (groupTitle != m_currentNavGroup) {
        m_currentNavGroup = groupTitle;
        auto *caption = new QListWidgetItem(groupTitle, m_nav);
        caption->setFlags(Qt::NoItemFlags);
        caption->setData(Qt::UserRole + 1, true);
    }
    const int pageIndex = m_stack->addWidget(page);
    auto *item = new QListWidgetItem(title, m_nav);
    item->setData(Qt::UserRole, pageIndex);
    m_sectionRows.insert(QString::fromUtf8(sectionId), m_nav->row(item));
}

void SettingsPage::showSection(const QString &pageId)
{
    if (pageId.startsWith(QLatin1String("settings_")))
        openSettingsSection(pageId.mid(int(qstrlen("settings_"))));
}

bool SettingsPage::openSettingsSection(const QString &sectionId)
{
    if (!m_sectionRows.contains(sectionId))
        return false;
    m_nav->setCurrentRow(m_sectionRows.value(sectionId));
    return true;
}

QWidget *SettingsPage::buildClubPage()
{
    QVBoxLayout *cards = nullptr;
    QWidget *page = makePage(tr("Club"),
                             tr("Your club in this save: name and logo for the window header, "
                                "the second team and the favorite tactics."),
                             &cards);

    QVBoxLayout *body = nullptr;
    cards->addWidget(makeCard(tr("Club"), QString(), &body));
    QFormLayout *form = makeForm(body);
    m_userClubCombo = sized(new QComboBox, kFieldWidth);
    m_secondClubCombo = sized(new QComboBox, kFieldWidth);
    m_fullClubNameEdit = sized(new QLineEdit, kFieldWidth);
    m_fullClubNameEdit->setPlaceholderText(tr("As it should appear in the header"));
    m_stadiumEdit = sized(new QLineEdit, kFieldWidth);
    m_clubCountryEdit = sized(new QLineEdit, kShortWidth);
    m_clubCountryEdit->setMaxLength(3);
    m_clubCountryEdit->setPlaceholderText(QStringLiteral("GER"));
    addRow(form, tr("My club"), m_userClubCombo);
    addRow(form, tr("Second team"), m_secondClubCombo);
    addRow(form, tr("Full club name"), m_fullClubNameEdit);
    addRow(form, tr("Stadium"), m_stadiumEdit);
    addRow(form, tr("Club country"), m_clubCountryEdit);
    addHint(form, tr("My club and second team come from the imported players. The second team "
                     "(for example the reserves or U23) counts as part of your own squad, for "
                     "loans and the youth XI, for instance. Club name and stadium appear in the "
                     "window header. The club country is the three-letter nation code from the "
                     "game; it drives the domestic filter in scouting."));

    // Logo (PNG) shown in the header — applied immediately, per save.
    cards->addWidget(makeCard(tr("Club logo"),
                              tr("Shown in the window header and on the start screen. Applied "
                                 "immediately."),
                              &body));
    m_logoPreview = new QLabel;
    m_logoPreview->setObjectName(QStringLiteral("imageWell"));
    m_logoPreview->setFixedSize(96, 64);
    m_logoPreview->setAlignment(Qt::AlignCenter);
    auto *chooseLogoButton = new QPushButton(tr("Choose image …"));
    m_logoRemoveButton = new QPushButton(tr("Remove"));
    body->addLayout(hbox({m_logoPreview, chooseLogoButton, m_logoRemoveButton}));
    connect(chooseLogoButton, &QPushButton::clicked, this, &SettingsPage::chooseLogo);
    connect(m_logoRemoveButton, &QPushButton::clicked, this, &SettingsPage::removeLogo);

    cards->addWidget(makeCard(tr("Favourite Tactics"), QString(), &body));
    form = makeForm(body);
    m_favTactic1Combo = sized(new QComboBox, kFieldWidth);
    m_favTactic2Combo = sized(new QComboBox, kFieldWidth);
    addRow(form, tr("Primary tactic"), m_favTactic1Combo);
    addRow(form, tr("Secondary tactic"), m_favTactic2Combo);
    addHint(form, tr("The favorite tactics are preselected on Overview, Lineup, Squad and "
                     "Transfers. The primary one sets the roles on the Development page."));

    finishPage(cards);
    return page;
}

QWidget *SettingsPage::buildNationalPage()
{
    QVBoxLayout *cards = nullptr;
    QWidget *page = makePage(tr("National Team"),
                             tr("Entering a team name turns on national team management."),
                             &cards);

    QVBoxLayout *body = nullptr;
    cards->addWidget(makeCard(tr("National Team"), QString(), &body));
    QFormLayout *form = makeForm(body);
    m_natNameEdit = sized(new QLineEdit, kFieldWidth);
    m_natNameEdit->setPlaceholderText(tr("e.g. National team U21"));
    m_natCodeEdit = sized(new QLineEdit, kShortWidth);
    m_natCodeEdit->setMaxLength(3);
    m_natCodeEdit->setPlaceholderText(QStringLiteral("GER"));
    m_natAgeSpin = sized(new QSpinBox, kNumberWidth);
    m_natAgeSpin->setRange(15, 99);
    m_natAgeSpin->setValue(99);
    m_natAgeSpin->setToolTip(tr("99 = no age limit (senior national team); e.g. 21 for U21."));
    m_natFav1Combo = sized(new QComboBox, kFieldWidth);
    m_natFav2Combo = sized(new QComboBox, kFieldWidth);
    addRow(form, tr("Team name"), m_natNameEdit);
    addRow(form, tr("Country code"), m_natCodeEdit);
    addRow(form, tr("Age limit"), hbox({m_natAgeSpin, caption(tr("99 = none"))}));
    addRow(form, tr("Primary tactic"), m_natFav1Combo);
    addRow(form, tr("Secondary tactic"), m_natFav2Combo);

    // National flag (PNG) shown in the header while in national mode, mirroring
    // the club logo. Applied immediately, per save.
    cards->addWidget(makeCard(tr("Flag"),
                              tr("Shown in the window header while you manage the national "
                                 "team. Applied immediately."),
                              &body));
    m_flagPreview = new QLabel;
    m_flagPreview->setObjectName(QStringLiteral("imageWell"));
    m_flagPreview->setFixedSize(96, 64);
    m_flagPreview->setAlignment(Qt::AlignCenter);
    auto *chooseFlagButton = new QPushButton(tr("Choose image …"));
    m_flagRemoveButton = new QPushButton(tr("Remove"));
    body->addLayout(hbox({m_flagPreview, chooseFlagButton, m_flagRemoveButton}));
    connect(chooseFlagButton, &QPushButton::clicked, this, &SettingsPage::chooseFlag);
    connect(m_flagRemoveButton, &QPushButton::clicked, this, &SettingsPage::removeFlag);

    finishPage(cards);
    return page;
}

QWidget *SettingsPage::buildRegistrationPage()
{
    QVBoxLayout *cards = nullptr;
    QWidget *page = makePage(tr("Squad Registration"),
                             tr("Rules the registration assistant checks the squad list "
                                "against. Wage budget and minimum wage are set directly on "
                                "the Squad Registration page."),
                             &cards);

    m_registrationUnavailable =
        caption(tr("No registration rules are available for this Football Manager version."));
    cards->addWidget(m_registrationUnavailable);

    QVBoxLayout *body = nullptr;
    auto *card = makeCard(tr("Registration rules"), QString(), &body);
    m_registrationCard = card;
    QFormLayout *form = makeForm(body);
    m_registrationLeagueCombo = sized(new QComboBox, kFieldWidth);
    m_registrationUefaCheck =
        new QCheckBox(tr("Champions League / Europa League / Conference League"));
    m_registrationMinGkSpin = sized(new QSpinBox, kNumberWidth);
    m_registrationMinGkSpin->setRange(0, 5);
    m_registrationMinGkSpin->setToolTip(
        tr("No rule requires it, but registering fewer than two goalkeepers is risky."));
    addRow(form, tr("League"), m_registrationLeagueCombo);
    addRow(form, tr("European cups"), m_registrationUefaCheck);
    addRow(form, tr("Minimum goalkeepers"), m_registrationMinGkSpin);
    addHint(form,
            tr("Enables the home-grown / club-grown / U21 markings (edit player, right-click → "
               "Registration) and the registration assistant as soon as a competition requires "
               "a squad list. 'Default' and leagues with 99 places (Bundesliga, Ligue 1, "
               "Austria) have no restriction: every player may play there. Checked are squad "
               "size and players trained in the country and at the club; the analyzer does not "
               "check limits for foreign or non-EU players. 'Default' applies to every league "
               "whose rules are not stored yet. How to request more leagues is described in "
               "the README."));
    cards->addWidget(card);

    finishPage(cards);
    return page;
}

QWidget *SettingsPage::buildImportPage()
{
    QVBoxLayout *cards = nullptr;
    QWidget *page = makePage(tr("Import"),
                             tr("Where player data comes from and how it is read."),
                             &cards);

    QVBoxLayout *body = nullptr;
    cards->addWidget(makeCard(tr("Football Manager Version"), QString(), &body));
    QFormLayout *form = makeForm(body);
    m_fmVersionCombo = sized(new QComboBox, kFieldWidth);
    for (const FmDataVersion &version : fmDataVersions()) {
        m_fmVersionCombo->addItem(version.supported
                                      ? version.displayName
                                      : tr("%1 (not yet supported)")
                                            .arg(version.displayName),
                                  version.id);
        if (!version.supported)
            m_fmVersionCombo->setItemData(m_fmVersionCombo->count() - 1, false,
                                          Qt::UserRole - 1); // disable row
    }
    addRow(form, tr("Version of this save"), m_fmVersionCombo);
    addHint(form, tr("Determines how the player attributes are read from the export, which roles "
                     "and tactics apply and how the attributes are weighted. The version is "
                     "chosen when a save is created and is fixed as soon as it contains players. "
                     "Football Manager 2024 and 2027 are supported."));

    cards->addWidget(makeCard(tr("HTML/CSV export"), QString(), &body));
    form = makeForm(body);
    m_importDirEdit = sized(new QLineEdit, kPathWidth);
    auto *importDirBrowse = new QPushButton(tr("Browse …"));
    auto *importDirOpen = new QPushButton(tr("Open"));
    importDirOpen->setToolTip(tr("Open folder in the file manager"));
    addRow(form, tr("Default folder"), hbox({m_importDirEdit, importDirBrowse, importDirOpen}));
    addHint(form, tr("Start folder of the file dialog when uploading HTML and CSV exports. Empty = "
                     "automatic: the game folder of the Football Manager version under 'Sports "
                     "Interactive' in the current user's Documents folder (if it exists)."));

    m_gameLanguageCombo = sized(new QComboBox, kFieldWidth);
    m_gameLanguageCombo->addItem(tr("Automatic (from the column headers)"),
                                 QString::fromLatin1(GameLanguage::kAuto));
    for (const QString &code : GameLanguage::codes())
        m_gameLanguageCombo->addItem(GameLanguage::nativeName(code), code);
    addRow(form, tr("Game language"), m_gameLanguageCombo);
    addHint(form, tr("The language Football Manager runs in. The game writes column headers and "
                     "values such as positions or foot strength in this language. It can differ "
                     "from the language of the analyzer. Automatic recognises the language by the "
                     "column headers; if the headers don't tell, English is assumed. Saves (.fm) "
                     "don't depend on the language."));

    // The effective folder right now: the (possibly unsaved) edit content when
    // it points to an existing folder, otherwise the automatic default.
    const auto currentImportDir = [this] {
        const QString text = m_importDirEdit->text().trimmed();
        return (!text.isEmpty() && QDir(text).exists())
                   ? text
                   : AppConfig::defaultHtmlExportDir(m_context.fmVersionId());
    };
    connect(importDirBrowse, &QPushButton::clicked, this, [this, currentImportDir] {
        const QString dir = QFileDialog::getExistingDirectory(
            this, tr("Choose default folder for HTML/CSV import"), currentImportDir());
        if (!dir.isEmpty())
            m_importDirEdit->setText(QDir::toNativeSeparators(dir));
    });
    connect(importDirOpen, &QPushButton::clicked, this, [currentImportDir] {
        QDesktopServices::openUrl(QUrl::fromLocalFile(currentImportDir()));
    });

    // FM27 has no export of its own: the shipped view filters (.fmf) give the
    // game's list screens the columns the analyzer reads. The standard tactic
    // ships as a game file too, so it can be tried in FM27 itself.
    const auto installIntoFm27 = [this](const QString &resourceDir, const QString &gameFolder,
                                        const QString &title) {
        const QString target =
            QDir(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation))
                .filePath(QStringLiteral("Sports Interactive/Football Manager 27/") + gameFolder);
        if (!QDir().mkpath(target)) {
            QMessageBox::warning(this, title,
                                 tr("The folder %1 could not be created.")
                                     .arg(QDir::toNativeSeparators(target)));
            return;
        }
        QStringList copied;
        const QDir source(resourceDir);
        for (const QString &name : source.entryList({QStringLiteral("*.fmf")}, QDir::Files)) {
            const QString dest = QDir(target).filePath(name);
            QFile::remove(dest);
            if (QFile::copy(source.filePath(name), dest)) {
                QFile::setPermissions(dest, QFile::ReadOwner | QFile::WriteOwner
                                                | QFile::ReadUser | QFile::WriteUser);
                copied << name;
            }
        }
        if (copied.isEmpty()) {
            QMessageBox::warning(this, title,
                                 tr("No file could be copied to %1.")
                                     .arg(QDir::toNativeSeparators(target)));
            return;
        }
        QMessageBox::information(this, title,
                                 tr("%n files copied to %1:\n%2", nullptr, copied.size())
                                     .arg(QDir::toNativeSeparators(target),
                                          copied.join(QLatin1Char('\n'))));
    };

    cards->addWidget(makeCard(tr("Football Manager 27"),
                              tr("Game files for Football Manager 27."),
                              &body));
    form = makeForm(body);
    auto *viewsButton = new QPushButton(tr("Install views"));
    auto *tacticButton = new QPushButton(tr("Install sample tactics"));
    addRow(form, tr("Game files"), hbox({viewsButton, tacticButton}));
    addHint(form,
            tr("Views: copies the bundled views (squad, player database, shortlist) into the "
               "'views' folder of Football Manager 27. In the game you load them from the list's "
               "views menu. Existing files with the same name are replaced, other views stay "
               "untouched.\n"
               "\n"
               "Sample tactics: copies the two bundled sample tactics (Control Press · 4-2-3-1 "
               "and Counter Surge · 3-4-2-1) as game files into the 'tactics' folder of Football "
               "Manager 27. In the game you load them in the tactics view via loading a tactic. "
               "They are already built into the analyzer; you create your own tactics in the "
               "tactic editor or import them."));
    connect(viewsButton, &QPushButton::clicked, this, [this, installIntoFm27] {
        installIntoFm27(QStringLiteral(":/views"), QStringLiteral("views"),
                        tr("FM27 views"));
    });
    connect(tacticButton, &QPushButton::clicked, this, [this, installIntoFm27] {
        installIntoFm27(QStringLiteral(":/tactics"), QStringLiteral("tactics"),
                        tr("FM27 tactics"));
    });

    m_attributeMaskingCheck = new QCheckBox(tr("Attribute masking as in the game"));
    addRow(form, tr("Reading a save"), m_attributeMaskingCheck);
    addHint(form, tr("Applies when you read an FM27 save (.fm). When on, your squad, very "
                     "well-known players and well-scouted players are exact; everyone else comes "
                     "with ranges the analyzer makes itself. When off, all values are exact. "
                     "Ability and potential are never read."));

    m_hiddenAttributesCheck = new QCheckBox(tr("Also read hidden attributes"));
    addRow(form, tr("Hidden attributes"), m_hiddenAttributesCheck);
    {
        QStringList names;
        for (int index = kFirstHiddenAttr; index < kAttrCount; ++index)
            names << GameTerms::attribute(attrNames()[size_t(index)]);
        addHint(form, tr("Off by default. The game keeps these values hidden: %1. When on, the "
                         "next read of an FM27 save (.fm) imports them exactly for every player, "
                         "and DWRS rating profiles can weight them (weight 0 until you change it). "
                         "This shows more than the game does. When off, they are deleted from this "
                         "save's data.")
                          .arg(QLocale().createSeparatedList(names)));
    }

    m_liveSaveCheck = new QCheckBox(tr("Follow save live"));
    addRow(form, tr("Follow live"), m_liveSaveCheck);
    m_liveSaveEdit = sized(new QLineEdit, kPathWidth);
    m_liveSaveEdit->setPlaceholderText(tr("Choose an FM27 save (.fm)"));
    auto *liveSaveBrowse = new QPushButton(tr("Browse …"));
    addRow(form, tr("Save file"), hbox({m_liveSaveEdit, liveSaveBrowse}));
    addHint(form, tr("While the Analyzer is open, it reads this save again automatically as soon "
                     "as the game has saved it, autosaves included. It always takes the newest "
                     "file of the career, including the versions “(v02)”, “(v03)”. If you save "
                     "under a new name in the game, choose the new file here."));
    connect(liveSaveBrowse, &QPushButton::clicked, this, [this] {
        QString start = m_liveSaveEdit->text().trimmed();
        if (start.isEmpty())
            start = QFileInfo(AppConfig::defaultGraphicsDir(m_context.fmVersionId()))
                        .absolutePath()
                    + QStringLiteral("/games");
        const QString path = QFileDialog::getOpenFileName(
            this, tr("Choose FM27 save"), start,
            tr("FM27 saves (*.fm);;All files (*)"));
        if (path.isEmpty())
            return;
        m_liveSaveEdit->setText(QDir::toNativeSeparators(path));
        m_liveSaveCheck->setChecked(true);
    });

    finishPage(cards);
    return page;
}

QWidget *SettingsPage::buildHistoryPage()
{
    QVBoxLayout *cards = nullptr;
    QWidget *page = makePage(tr("History and data freshness"),
                             tr("What the analyzer keeps over time and when players count as "
                                "outdated."),
                             &cards);

    QVBoxLayout *body = nullptr;
    cards->addWidget(makeCard(tr("Player history"), QString(), &body));
    QFormLayout *form = makeForm(body);
    m_historyAllCheck = new QCheckBox(tr("Keep history for all players"));
    addRow(form, tr("Scope"), m_historyAllCheck);
    addHint(form, tr("When an FM27 save is read in, the analyzer keeps one state per in-game "
                     "month of the attributes, average rating, value and wage, but only when "
                     "something changed. Unticked, this applies to your squad, the second "
                     "team, the shortlist, the national squad and players from your scouting. "
                     "Ticked, to every player read in; the database grows considerably. The "
                     "current season and the two before it stay monthly; older seasons are "
                     "condensed to their end-of-season state."));
    m_seasonStartEdit = sized(new QDateEdit, 160);
    m_seasonStartEdit->setDisplayFormat(QStringLiteral("d. MMMM"));
    m_seasonStartEdit->setDateRange(QDate(2001, 1, 1), QDate(2001, 12, 31));
    m_seasonStartEdit->setCalendarPopup(false);
    addRow(form, tr("Season start"), m_seasonStartEdit);
    addHint(form, tr("From this day on the history counts a new season, for example for the "
                     "season shown on the overview and when condensing old seasons. 1 July fits "
                     "most European leagues; for leagues that play in the calendar year, use 1 "
                     "January."));

    cards->addWidget(makeCard(tr("Data freshness"), QString(), &body));
    form = makeForm(body);
    m_staleUploadsSpin = sized(new QSpinBox, kNumberWidth);
    m_staleUploadsSpin->setRange(1, 50);
    m_retirementAgeSpin = sized(new QSpinBox, kNumberWidth);
    m_retirementAgeSpin->setRange(25, 60);
    addRow(form, tr("Outdated after missed full exports (Y)"), m_staleUploadsSpin);
    addRow(form, tr("Retired from age (X)"), m_retirementAgeSpin);
    addHint(form, tr("An import with at least a quarter as many players as the last full export "
                     "counts as a full export itself. Smaller exports (squad, shortlist, "
                     "scouting) only refresh their own players. Anyone missing from the last Y "
                     "full exports counts as stale and is hidden from matrices, suggestions and "
                     "pools, except players of your club and the shortlist. If they are also at "
                     "least X years old, they are shown as Retired."));

    finishPage(cards);
    return page;
}

QWidget *SettingsPage::buildGraphicsPage()
{
    QVBoxLayout *cards = nullptr;
    QWidget *page = makePage(tr("Portraits and crests"),
                             tr("Optional: player faces and club logos from installed graphics "
                                "packs. Without this setting nothing changes."),
                             &cards);

    // Optional: portraits and crests from the game's graphics folder (face
    // and logo packs). Off by default; without it nothing changes anywhere.
    QVBoxLayout *body = nullptr;
    cards->addWidget(makeCard(tr("Graphics folder"), QString(), &body));
    m_graphicsCheck = new QCheckBox(tr("Use portraits and crests from the graphics folder"));
    body->addWidget(m_graphicsCheck);
    m_graphicsBody = new QWidget;
    auto *graphicsLayout = new QVBoxLayout(m_graphicsBody);
    graphicsLayout->setContentsMargins(0, 4, 0, 0);
    graphicsLayout->setSpacing(12);
    body->addWidget(m_graphicsBody);
    QFormLayout *form = makeForm(graphicsLayout);
    addHint(form, tr("Only useful if you have installed graphics packs (player faces, club "
                     "logos) for Football Manager. The analyzer reads the mappings from the "
                     "packs' config.xml files and shows portraits by player ID and crests by "
                     "club ID. Nothing in the graphics folder is changed."));

    m_graphicsDirEdit = sized(new QLineEdit, kPathWidth);
    auto *graphicsBrowse = new QPushButton(tr("Browse …"));
    auto *graphicsRescan = new QPushButton(tr("Rescan"));
    graphicsRescan->setToolTip(tr("Reads the folder again, e.g. after installing a new "
                                  "graphics pack."));
    addRow(form, tr("Folder"), hbox({m_graphicsDirEdit, graphicsBrowse, graphicsRescan}));
    m_graphicsStatus = caption(QString());
    form->addRow(QString(), m_graphicsStatus);

    // The own club's FM id: exports carry no club ids, so it is set once
    // here (typed, or read from the file name of the chosen crest).
    m_clubFmIdEdit = sized(new QLineEdit, kNumberWidth + 28);
    m_clubFmIdEdit->setValidator(new QRegularExpressionValidator(
        QRegularExpression(QStringLiteral("\\d{0,10}")), m_clubFmIdEdit));
    m_graphicsCrestPreview = new QLabel;
    m_graphicsCrestPreview->setObjectName(QStringLiteral("imageWell"));
    m_graphicsCrestPreview->setFixedSize(40, 40);
    m_graphicsCrestPreview->setAlignment(Qt::AlignCenter);
    auto *pickCrest = new QPushButton(tr("Choose crest …"));
    addRow(form, tr("Club ID of my club"),
           hbox({m_clubFmIdEdit, m_graphicsCrestPreview, pickCrest}));
    addHint(form, tr("Exports contain no club IDs. Enter your club's ID or pick its crest in "
                     "the logo pack (the number in the file name, e.g. 1234_club.png, is the "
                     "ID). A club logo you chose yourself (Club page) takes precedence."));
    m_graphicsBody->setVisible(false);
    connect(m_graphicsCheck, &QCheckBox::toggled, m_graphicsBody, &QWidget::setVisible);
    connect(m_graphicsCheck, &QCheckBox::toggled, this, &SettingsPage::updateGraphicsStatus);

    const auto currentGraphicsDir = [this] {
        const QString text = m_graphicsDirEdit->text().trimmed();
        return text.isEmpty() ? AppConfig::defaultGraphicsDir(m_context.fmVersionId()) : text;
    };
    connect(graphicsBrowse, &QPushButton::clicked, this, [this, currentGraphicsDir] {
        const QString dir = QFileDialog::getExistingDirectory(
            this, tr("Choose graphics folder"), currentGraphicsDir());
        if (!dir.isEmpty())
            m_graphicsDirEdit->setText(QDir::toNativeSeparators(dir));
    });
    connect(graphicsRescan, &QPushButton::clicked, this,
            [this] { m_context.applyGraphicsSettings(true); });
    connect(pickCrest, &QPushButton::clicked, this, [this, currentGraphicsDir] {
        const QString file = QFileDialog::getOpenFileName(
            this, tr("Choose your club's crest"), currentGraphicsDir(),
            tr("Images (*.png *.jpg *.jpeg);;All files (*)"));
        if (file.isEmpty())
            return;
        const QRegularExpressionMatch match =
            QRegularExpression(QStringLiteral("^(\\d{1,10})")).match(QFileInfo(file).baseName());
        if (!match.hasMatch()) {
            QMessageBox::information(
                this, tr("Club ID"),
                tr("The file name contains no club ID. Please enter the ID by hand or "
                   "choose the image as club logo on the Club page."));
            return;
        }
        m_clubFmIdEdit->setText(match.captured(1));
    });
    connect(m_clubFmIdEdit, &QLineEdit::textChanged, this, &SettingsPage::updateGraphicsStatus);
    connect(&m_context.graphics(), &GraphicsLibrary::stateChanged, this,
            &SettingsPage::updateGraphicsStatus);

    finishPage(cards);
    return page;
}

QWidget *SettingsPage::buildWeightsPage()
{
    QVBoxLayout *cards = nullptr;
    QWidget *page = makePage(tr("DWRS Rating"),
                             tr("A rating profile defines how attributes enter the DWRS "
                                "rating. Each save uses exactly one profile."),
                             &cards);

    QVBoxLayout *activeBody = nullptr;
    cards->addWidget(makeCard(tr("This save's profile"), QString(), &activeBody));
    m_activeRatingLabel = new QLabel;
    m_activeRatingLabel->setObjectName(QStringLiteral("activeRatingProfile"));
    m_activeRatingLabel->setWordWrap(true);
    m_activeRatingLabel->setTextFormat(Qt::PlainText);
    m_activeRatingLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    activeBody->addWidget(m_activeRatingLabel);
    activeBody->addWidget(foldableHint(
        tr("Switching the profile recalculates all ratings of the save in the background. "
           "The history shows the switch as a marker; no development is calculated across "
           "it. Older ratings stay stored unchanged.")));

    QVBoxLayout *profileBody = nullptr;
    cards->addWidget(makeCard(tr("Rating profiles"),
        tr("Edit drafts, save and exchange profiles."), &profileBody));
    m_ratingProfileEditor = new RatingProfileEditor(
        QDir(m_context.paths().dataDir()).filePath(QStringLiteral("rating_profiles.json")),
        m_context.fmVersionId());
    m_ratingProfileEditor->setMinimumHeight(600);
    profileBody->addWidget(m_ratingProfileEditor);
    QString builtinError;
    const auto builtins = loadBuiltinRatingProfiles(&builtinError);
    if (builtins.isEmpty()) {
        qWarning("DWRS built-in profiles unavailable: %s", qPrintable(builtinError));
        profileBody->addWidget(caption(tr("The built-in profiles could not be loaded.")));
    } else m_ratingProfileEditor->installBuiltins(builtins);
    connect(m_ratingProfileEditor, &RatingProfileEditor::librarySaved, this, [this] {
        m_context.reloadRatingLibrary();
    });
    connect(m_ratingProfileEditor, &RatingProfileEditor::activateRequested, this, [this](const QString &id) {
        m_context.reloadRatingLibrary();
        const QString error = m_context.activateRatingProfile(id);
        if (!error.isEmpty())
            QMessageBox::warning(this, tr("Rating profile"), error);
        updateActiveRatingProfile();
    });
    const auto updateCurveTheme = [this] {
        QPalette palette;
        palette.setColor(QPalette::Base, m_theme.surface());
        palette.setColor(QPalette::Text, m_theme.text());
        auto grid = m_theme.text(); grid.setAlpha(45);
        palette.setColor(QPalette::Mid, grid);
        palette.setColor(QPalette::Highlight, m_theme.accentUi());
        m_ratingProfileEditor->setChartPalette(palette);
    };
    connect(&m_theme, &ThemeManager::themeChanged, m_ratingProfileEditor, updateCurveTheme);
    updateCurveTheme();

    const auto makeSpin = [](double max = 20.0) {
        auto *spin = sized(new QDoubleSpinBox, kNumberWidth);
        spin->setRange(0.0, max);
        spin->setDecimals(2);
        spin->setSingleStep(0.1);
        return spin;
    };

    m_weightsVersionLabel = caption(QString());
    cards->addWidget(m_weightsVersionLabel);

    // Field players and goalkeepers side by side: same kind, same size.
    auto *pair = new QHBoxLayout;
    pair->setSpacing(16);
    QVBoxLayout *body = nullptr;
    auto *fieldCard = makeCard(tr("Outfield players"), QString(), &body);
    QFormLayout *form = makeForm(body, 150);
    for (const QString &category : weightCategoryOrder()) {
        auto *spin = makeSpin();
        m_weightSpins.insert(category, spin);
        addRow(form, category, spin);
    }
    body->addStretch(1);
    pair->addWidget(fieldCard, 1);
    auto *gkCard = makeCard(tr("Goalkeepers"), QString(), &body);
    form = makeForm(body, 150);
    for (const QString &category : gkWeightCategoryOrder()) {
        auto *spin = makeSpin();
        m_gkWeightSpins.insert(category, spin);
        addRow(form, category, spin);
    }
    pair->addWidget(gkCard, 1);
    cards->addLayout(pair);
    // Since 2.3.0 group weights and role factors live in the rating profile
    // (existing values became "My weights"). The controls stay hidden so the
    // stored values are kept unchanged.
    fieldCard->setVisible(false);
    gkCard->setVisible(false);
    m_weightsVersionLabel->setVisible(false);

    auto *multiplierCard = makeCard(tr("Role Multipliers"), QString(), &body);
    multiplierCard->setVisible(false);
    cards->addWidget(multiplierCard);
    form = makeForm(body);
    m_keyMultSpin = makeSpin();
    m_prefMultSpin = makeSpin();
    addRow(form, tr("Key attributes"), m_keyMultSpin);
    addRow(form, tr("Preferred attributes"), m_prefMultSpin);

    cards->addWidget(makeCard(tr("Playing time weights"),
                              tr("Weight per agreed playing time."),
                              &body));
    auto *aptGrid = new QGridLayout;
    aptGrid->setContentsMargins(0, 0, 0, 0);
    aptGrid->setHorizontalSpacing(24);
    aptGrid->setVerticalSpacing(12);
    QStringList allApt = fieldPlayerAptOptions() + gkAptOptions();
    allApt.removeDuplicates();
    allApt.removeAll(QStringLiteral("None"));
    const int rows = (int(allApt.size()) + 1) / 2;
    for (int i = 0; i < allApt.size(); ++i) {
        auto *spin = makeSpin(5.0);
        m_aptSpins.insert(allApt.at(i), spin);
        auto *label = new QLabel(allApt.at(i));
        const int column = (i / rows) * 2;
        aptGrid->addWidget(label, i % rows, column);
        aptGrid->addWidget(spin, i % rows, column + 1);
    }
    aptGrid->setColumnMinimumWidth(0, 180);
    aptGrid->setColumnMinimumWidth(2, 180);
    aptGrid->setColumnMinimumWidth(1, kNumberWidth + 24); // gap before the second pair
    aptGrid->setColumnStretch(4, 1);
    body->addLayout(aptGrid);

    cards->addWidget(makeCard(tr("Recalculation"), QString(), &body));
    auto *recalcButton = new QPushButton(tr("Recalculate all ratings"));
    body->addLayout(hbox({recalcButton}));
    body->addWidget(foldableHint(
        tr("Recalculates the ratings of all players in the active save with this save's "
           "profile. Unsaved changes on this page are not taken into account.")));
    connect(recalcButton, &QPushButton::clicked, this, &SettingsPage::recalcRequested);

    finishPage(cards);
    return page;
}

QWidget *SettingsPage::buildPersonalityPage()
{
    QVBoxLayout *cards = nullptr;
    QWidget *page = makePage(tr("Personalities"),
        tr("Classification for talent score, analysis and filters, for this save's FM "
           "version."), &cards);
    QVBoxLayout *body = nullptr;
    cards->addWidget(makeCard(tr("Personalities"), QString(), &body));
    m_personalityTable = new QTableWidget;
    m_personalityTable->setColumnCount(3);
    m_personalityTable->setHorizontalHeaderLabels({tr("Personality"), QStringLiteral("FM24"),
                                                   QStringLiteral("FM27")});
    m_personalityTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_personalityTable->verticalHeader()->hide();
    m_personalityTable->setMinimumHeight(480);
    body->addWidget(m_personalityTable);
    auto *reset = new QPushButton(tr("Restore standard"));
    body->addWidget(reset);
    connect(reset, &QPushButton::clicked, this, [this] {
        for (int row = 0; row < m_personalityTable->rowCount(); ++row) {
            const QString category = personalityDefaults().value(
                m_personalityTable->item(row, 0)->data(Qt::UserRole).toString(), QStringLiteral("neutral"));
            for (int col = 1; col <= 2; ++col) {
                if (m_personalityTable->isColumnHidden(col))
                    continue; // only the save's own FM version
                auto *combo = qobject_cast<QComboBox *>(m_personalityTable->cellWidget(row, col));
                combo->setCurrentIndex(combo->findData(category));
            }
        }
    });
    cards->addStretch();
    return page;
}

void SettingsPage::refreshPersonalities()
{
    m_personalityRoots.clear();
    QSet<QString> names;
    for (auto it = personalityDefaults().cbegin(); it != personalityDefaults().cend(); ++it)
        names.insert(it.key());
    ProfileStore store(m_context.database());
    for (const QString &version : {QStringLiteral("fm24"), QStringLiteral("fm27")}) {
        QByteArray json;
        if (!store.readDocument(ProfileStore::definitionsDocument(version), json)) {
            if (!store.errorString().isEmpty()) {
                m_personalityTable->setEnabled(false);
                return; // Never replace an unreadable document with defaults.
            }
            QString path = QStringLiteral(":/defaults/") + fmDataVersion(version).definitionsFileName;
            if (m_context.config().profileSeed() == QLatin1String("config.ini")
                && QFile::exists(m_context.paths().definitionsFile(version)))
                path = m_context.paths().definitionsFile(version);
            QFile file(path);
            if (file.open(QIODevice::ReadOnly))
                json = file.readAll();
        }
        QJsonParseError error;
        const QJsonDocument doc = QJsonDocument::fromJson(json, &error);
        if (error.error != QJsonParseError::NoError || !doc.isObject()) {
            m_personalityTable->setEnabled(false);
            return;
        }
        m_personalityRoots.insert(version, doc.object());
        for (const QString &name : doc.object().value(QStringLiteral("personalities")).toObject().keys())
            names.insert(name);
    }
    for (const Player &player : m_context.store().players())
        if (!player.personality.trimmed().isEmpty())
            names.insert(player.personality.trimmed());
    QStringList sorted(names.cbegin(), names.cend());
    sorted.sort(Qt::CaseInsensitive);
    m_personalityTable->setEnabled(true);
    m_personalityTable->setRowCount(sorted.size());
    for (int row = 0; row < sorted.size(); ++row) {
        // Shown in the UI language; the English name is the key.
        auto *name = new QTableWidgetItem(GameTerms::text(QStringLiteral("personality"), sorted[row]));
        name->setData(Qt::UserRole, sorted[row]);
        name->setFlags(name->flags() & ~Qt::ItemIsEditable);
        m_personalityTable->setItem(row, 0, name);
        for (int col = 1; col <= 2; ++col) {
            const QString version = col == 1 ? QStringLiteral("fm24") : QStringLiteral("fm27");
            const auto categories = m_personalityRoots.value(version)
                .value(QStringLiteral("personalities")).toObject();
            const QString category = categories.value(sorted[row]).toString(
                personalityDefaults().value(sorted[row], QStringLiteral("neutral")));
            auto *combo = new QComboBox;
            combo->addItem(tr("Good"), QStringLiteral("good"));
            combo->addItem(tr("Neutral"), QStringLiteral("neutral"));
            combo->addItem(tr("Bad"), QStringLiteral("bad"));
            combo->setCurrentIndex(combo->findData(category));
            combo->setProperty("originalCategory", category);
            m_personalityTable->setCellWidget(row, col, combo);
        }
    }
    // A save belongs to one FM version: show and edit only its column (the
    // other version's stored values stay as they are).
    const QString version = m_context.fmVersionId();
    const bool fm24 = version == QLatin1String("fm24"), fm27 = version == QLatin1String("fm27");
    m_personalityTable->setColumnHidden(1, fm27);
    m_personalityTable->setColumnHidden(2, fm24);
    m_personalityTable->horizontalHeaderItem(1)->setText(fm24 ? tr("Classification") : QStringLiteral("FM24"));
    m_personalityTable->horizontalHeaderItem(2)->setText(fm27 ? tr("Classification") : QStringLiteral("FM27"));
}

QWidget *SettingsPage::buildSquadPage()
{
    QVBoxLayout *cards = nullptr;
    QWidget *page = makePage(tr("Squad and analysis"),
                             tr("Thresholds for lineup, youth, loans and the gap "
                                "analysis."),
                             &cards);

    QVBoxLayout *body = nullptr;
    cards->addWidget(makeCard(tr("Lineup"), QString(), &body));
    QFormLayout *form = makeForm(body);
    m_naturalPosSpin = sized(new QDoubleSpinBox, kNumberWidth);
    m_naturalPosSpin->setRange(1.0, 2.0);
    m_naturalPosSpin->setDecimals(2);
    m_naturalPosSpin->setSingleStep(0.01);
    m_ipShareSpin = sized(new QSpinBox, kNumberWidth);
    m_ipShareSpin->setRange(0, 100);
    m_ipShareSpin->setSuffix(QStringLiteral(" %"));
    m_maxDepthRolesSpin = sized(new QSpinBox, kNumberWidth);
    m_maxDepthRolesSpin->setRange(1, 10);
    addRow(form, tr("Natural position bonus"), m_naturalPosSpin);
    addRow(form, tr("In-possession share (FM27+)"), m_ipShareSpin);
    addHint(form, tr("From FM27 every tactic has one line-up in possession and one out of "
                     "possession. A player's value is this share of the role in possession plus "
                     "the rest of the role out of possession. Default 50 %."));
    m_bridgeToleranceSpin = sized(new QDoubleSpinBox, kNumberWidth);
    m_bridgeToleranceSpin->setRange(0.0, AppConfig::kMaxBridgeTolerance);
    m_bridgeToleranceSpin->setDecimals(2);
    m_bridgeToleranceSpin->setSingleStep(0.25);
    addRow(form, tr("DWRS allowance for shorter paths"), m_bridgeToleranceSpin);
    addHint(form, tr("Maximum loss for the whole eleven compared with the original assignment. Also "
                     "applies to the weighted selection score. 0 allows ties only. Within the allowance, "
                     "manual side preferences come first, then short paths. The selected players stay the "
                     "same."));
    m_offPositionSpin = sized(new QDoubleSpinBox, kNumberWidth);
    m_offPositionSpin->setRange(0.0, 1.0);
    m_offPositionSpin->setDecimals(2);
    m_offPositionSpin->setSingleStep(0.05);
    m_familiarityFullSpin = sized(new QSpinBox, kNumberWidth);
    m_familiarityFullSpin->setRange(1, 20);
    m_familiarityLowestSpin = sized(new QSpinBox, kNumberWidth);
    m_familiarityLowestSpin->setRange(1, 20);
    m_familiarityFactorSpin = sized(new QDoubleSpinBox, kNumberWidth);
    m_familiarityFactorSpin->setRange(0.0, 1.0);
    m_familiarityFactorSpin->setDecimals(2);
    m_familiarityFactorSpin->setSingleStep(0.05);
    m_familiarityShapeSpin = sized(new QDoubleSpinBox, kNumberWidth);
    m_familiarityShapeSpin->setRange(0.5, 5.0);
    m_familiarityShapeSpin->setDecimals(1);
    m_familiarityShapeSpin->setSingleStep(0.5);
    addRow(form, tr("Position familiarity: full value from"), m_familiarityFullSpin);
    addRow(form, tr("Position familiarity: cut-off"), m_familiarityLowestSpin);
    addRow(form, tr("Factor at the cut-off"), m_familiarityFactorSpin);
    addRow(form, tr("Curve shape"), m_familiarityShapeSpin);
    m_familiarityPreview = new QLabel;
    m_familiarityPreview->setWordWrap(false); // wrapped labels get clipped in this form
    addRow(form, tr("Preview"), m_familiarityPreview);
    addHint(form, tr("Position familiarity runs from 1 to 20 (the coloured dots in the game). "
                     "From 8 upwards a player plays a position without a measurable penalty, so "
                     "8 is the default for the full value. Below the cut-off (default 5) he is "
                     "not picked for that position. In between, his value there drops slightly "
                     "along the curve. You can change both values here; the factor at the cut-off "
                     "and the curve shape fine-tune the drop. Goalkeepers stay in goal."));
    for (QSpinBox *spin : {m_familiarityFullSpin, m_familiarityLowestSpin})
        connect(spin, &QSpinBox::valueChanged, this, [this] { updateFamiliarityPreview(); });
    for (QDoubleSpinBox *spin : {m_familiarityFactorSpin, m_familiarityShapeSpin})
        connect(spin, &QDoubleSpinBox::valueChanged, this, [this] { updateFamiliarityPreview(); });
    addRow(form, tr("Factor for a foreign position (FM27 and later)"), m_offPositionSpin);
    addHint(form, tr("For data without familiarity values (exports): if a player lacks the "
                     "position for a place, he can still stand in there so that no place stays "
                     "empty. His value on that place is multiplied by this factor. 0 turns this "
                     "off. Goalkeepers stay in goal. Default 0.80."));
    addRow(form, tr("Max. roles per depth player"), m_maxDepthRolesSpin);

    // Automatic line-up (FM27): which flank changes a player may make between
    // his place without and with the ball, and the specialist allowance.
    cards->addWidget(makeCard(tr("Automatic line-up (FM27 and later)"), QString(), &body));
    form = makeForm(body);
    m_sideLevelCombo = new QComboBox;
    m_sideLevelCombo->addItem(tr("Strict"), int(SideSwitch::Level::Strict));
    m_sideLevelCombo->addItem(tr("Balanced"), int(SideSwitch::Level::Balanced));
    m_sideLevelCombo->addItem(tr("Free"), int(SideSwitch::Level::Free));
    m_sideLevelCombo->addItem(tr("Custom"), int(SideSwitch::Level::Custom));
    addRow(form, tr("Side switches between the line-ups"), m_sideLevelCombo);

    // "Customize": one row per line, one checkbox per kind of switch.
    auto *grid = new QGridLayout;
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setHorizontalSpacing(16);
    grid->addWidget(caption(tr("Line without the ball")), 0, 0);
    grid->addWidget(caption(tr("Left ↔ right")), 0, 1);
    grid->addWidget(caption(tr("Centre ↔ flank")), 0, 2);
    const QStringList lines{tr("Defence"), tr("Wing-backs and defensive midfield"), tr("Midfield"),
                            tr("Attacking midfield"), tr("Strikers")};
    for (int line = 0; line < SideSwitch::kLineCount; ++line) {
        grid->addWidget(new QLabel(lines[line]), line + 1, 0);
        auto *leftRight = new QCheckBox;
        auto *centre = new QCheckBox;
        leftRight->setAccessibleName(lines[line] + QStringLiteral(": ") + tr("Left ↔ right"));
        centre->setAccessibleName(lines[line] + QStringLiteral(": ") + tr("Centre ↔ flank"));
        if (line == SideSwitch::Strikers) // no flank places in the striker line
            leftRight->setEnabled(false);
        grid->addWidget(leftRight, line + 1, 1, Qt::AlignHCenter);
        grid->addWidget(centre, line + 1, 2, Qt::AlignHCenter);
        m_sideLeftRightChecks << leftRight;
        m_sideCentreChecks << centre;
        for (QCheckBox *box : {leftRight, centre})
            connect(box, &QCheckBox::toggled, this, [this] { updateSideLevelFromChecks(); });
    }
    auto *resetSides = new QPushButton(tr("Back to default (Balanced)"));
    connect(resetSides, &QPushButton::clicked, this,
            [this] { applySideLevel(int(SideSwitch::Level::Balanced)); });
    grid->addWidget(resetSides, SideSwitch::kLineCount + 1, 0, 1, 3, Qt::AlignLeft);
    auto *customBox = new QWidget;
    customBox->setLayout(grid);
    customBox->setVisible(false);
    auto *customToggle = new QToolButton;
    customToggle->setObjectName(QStringLiteral("foldButton"));
    customToggle->setText(tr("Customize"));
    customToggle->setCheckable(true);
    customToggle->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    customToggle->setArrowType(Qt::RightArrow);
    customToggle->setCursor(Qt::PointingHandCursor);
    connect(customToggle, &QToolButton::toggled, this, [customToggle, customBox](bool open) {
        customToggle->setArrowType(open ? Qt::DownArrow : Qt::RightArrow);
        customBox->setVisible(open);
    });
    form->addRow(QString(), customToggle);
    form->addRow(QString(), customBox);
    connect(m_sideLevelCombo, &QComboBox::activated, this, [this](int index) {
        const int level = m_sideLevelCombo->itemData(index).toInt();
        if (level != int(SideSwitch::Level::Custom))
            applySideLevel(level);
    });
    addHint(form, tr("Applies when the app picks the Best XI and B-team itself. Without the ball a "
                     "player has his base position; with the ball he may move elsewhere. Changes of "
                     "height are always allowed. Balanced keeps every player on his flank (left "
                     "stays left, right stays right), except on the attacking-midfield line, where "
                     "wingers may swap. Strict keeps wingers on their flank too, and keeps "
                     "defenders and defensive midfielders in the centre or on the flank. Free allows every switch. Places you set by "
                     "right-click are never restricted, and a place only stays empty if it would "
                     "without the rules too."));

    m_tieToleranceSpin = sized(new QDoubleSpinBox, kNumberWidth);
    m_tieToleranceSpin->setRange(0.0, AppConfig::kMaxBridgeTolerance);
    m_tieToleranceSpin->setDecimals(2);
    m_tieToleranceSpin->setSingleStep(0.5);
    addRow(form, tr("DWRS allowance for specialists"), m_tieToleranceSpin);
    addHint(form, tr("When two line-ups are almost equal, the one whose players know their positions "
                     "better wins: up to this many DWRS for the whole team. A clearly better "
                     "player still plays. 0 turns this off. Default 2."));

    cards->addWidget(makeCard(tr("Youth and loans"), QString(), &body));
    form = makeForm(body);
    m_outfielderAgeSpin = sized(new QSpinBox, kNumberWidth);
    m_outfielderAgeSpin->setRange(15, 30);
    m_goalkeeperAgeSpin = sized(new QSpinBox, kNumberWidth);
    m_goalkeeperAgeSpin->setRange(15, 35);
    m_minLoanTalentSpin = sized(new QSpinBox, kNumberWidth);
    m_minLoanTalentSpin->setRange(0, 200);
    m_minLoanAgeSpin = sized(new QSpinBox, kNumberWidth);
    m_minLoanAgeSpin->setRange(14, 25);
    m_youthLoanOverAgeSpin = sized(new QSpinBox, kNumberWidth);
    m_youthLoanOverAgeSpin->setRange(14, 25);
    addRow(form, tr("Youth: outfield players up to age"), m_outfielderAgeSpin);
    addRow(form, tr("Youth: goalkeepers up to age"), m_goalkeeperAgeSpin);
    addRow(form, tr("Min. talent score for loan"), m_minLoanTalentSpin);
    addRow(form, tr("Minimum age for loan"), m_minLoanAgeSpin);
    addRow(form, tr("Youth XI loan only above age"), m_youthLoanOverAgeSpin);

    cards->addWidget(makeCard(tr("Gap Analysis"), QString(), &body));
    form = makeForm(body);
    const auto makeGapSpin = [] {
        auto *spin = sized(new QDoubleSpinBox, kNumberWidth);
        spin->setRange(0.0, 50.0);
        spin->setDecimals(1);
        return spin;
    };
    m_displacementSpin = makeGapSpin();
    m_dropoffSpin = makeGapSpin();
    m_wrongSideSpin = makeGapSpin();
    addRow(form, tr("Displacement threshold"), m_displacementSpin);
    addRow(form, tr("Dropoff threshold"), m_dropoffSpin);
    addRow(form, tr("Wrong side penalty"), m_wrongSideSpin);

    finishPage(cards);
    return page;
}

QWidget *SettingsPage::buildTrainingPage()
{
    QVBoxLayout *cards = nullptr;
    QWidget *page = makePage(tr("Training"),
                             tr("Which attributes train up to which age and how strongly. "
                                "Drives the training recommendation."),
                             &cards);

    QVBoxLayout *body = nullptr;
    cards->addWidget(makeCard(tr("Training profile"), QString(), &body));
    m_trainingEditor = new TrainingProfileEditor;
    body->addWidget(m_trainingEditor);
    body->addWidget(foldableHint(
        tr("A band groups attributes that develop alike. Up to “fully trainable until” training "
           "works fully, then its effect drops linearly until “locked from”; “always” means never "
           "locked. The weight strengthens or weakens a band in the recommendation. Bands marked "
           "“Mentoring only” only appear as a mentoring note. Attributes without a band are not "
           "recommended. The profile belongs to this save.")));

    finishPage(cards);
    return page;
}

QWidget *SettingsPage::buildThemePage()
{
    QVBoxLayout *cards = nullptr;
    QWidget *page = makePage(tr("Appearance"),
                             tr("Colors and club header of this save."), &cards);

    // --- Preset + mode ---
    QVBoxLayout *body = nullptr;
    cards->addWidget(makeCard(tr("Colour Scheme"), QString(), &body));
    QFormLayout *form = makeForm(body);
    m_presetCombo = sized(new QComboBox, kFieldWidth);
    m_presetCombo->setMaxVisibleItems(20);
    m_templates = std::make_unique<ColorTemplateStore>(m_context.paths().colorTemplatesFile());
    m_templates->load();
    fillPresetCombo();
    m_modeCombo = sized(new QComboBox, kFieldWidth);
    m_modeCombo->addItem(tr("Night (dark)"), QStringLiteral("night"));
    m_modeCombo->addItem(tr("Day (light)"), QStringLiteral("day"));
    addRow(form, tr("Mode"), m_modeCombo);
    addRow(form, tr("Template"), m_presetCombo);
    auto *saveTemplateButton = new QPushButton(tr("Save as own template …"));
    saveTemplateButton->setToolTip(
        tr("Saves the colors below (day and night) as your own template. Own templates are "
           "available in every save and are kept across updates."));
    m_deleteTemplateButton = new QPushButton(tr("Delete template"));
    m_deleteTemplateButton->setEnabled(false);
    form->addRow(QString(), [&] {
        auto *w = new QWidget;
        w->setLayout(hbox({saveTemplateButton, m_deleteTemplateButton}));
        return w;
    }());
    connect(saveTemplateButton, &QPushButton::clicked, this, &SettingsPage::saveColorTemplate);
    connect(m_deleteTemplateButton, &QPushButton::clicked, this,
            &SettingsPage::deleteColorTemplate);
    addHint(form, tr("A preset sets a calm anthracite base and uses only the club colours as "
                     "accents (header, buttons, interaction). Colours below can then be freely "
                     "adjusted — that switches to 'Custom'."));

    connect(m_presetCombo, &QComboBox::activated, this, [this] {
        const QString id = m_presetCombo->currentData().toString();
        m_deleteTemplateButton->setEnabled(ColorTemplateStore::isTemplateId(id));
        if (id == QLatin1String("custom"))
            return;
        applyPresetToPending(id);
    });

    // --- Club header ---
    cards->addWidget(makeCard(tr("Club header"), QString(), &body));
    form = makeForm(body);
    m_headerStyleCombo = sized(new QComboBox, kFieldWidth);
    m_headerStyleCombo->addItem(tr("Club colors with crest"), QStringLiteral("gradient"));
    m_headerStyleCombo->addItem(tr("Single color (\"Header\" color)"), QStringLiteral("solid"));
    addRow(form, tr("Style"), m_headerStyleCombo);
    m_watermarkCheck = new QCheckBox(tr("Also show the crest as a subtle silhouette"));
    form->addRow(QString(), m_watermarkCheck);
    addHint(form, tr("The club header uses the \"Primary\" color as its surface and "
                     "\"Interaction\" as a narrow stripe. If the colors are too light or too "
                     "bright, the Analyzer darkens the surface just enough to keep name and "
                     "stadium readable."));
    connect(m_headerStyleCombo, &QComboBox::currentIndexChanged, this, [this] {
        m_watermarkCheck->setEnabled(m_headerStyleCombo->currentData().toString()
                                     != QLatin1String("solid"));
    });

    // --- Color roles: one row per role, night and day side by side ---
    cards->addWidget(makeCard(tr("Colors"),
                              tr("Click a color to open the color picker."), &body));
    const QList<QPair<QString, QString>> colorKeys = {
        {QStringLiteral("background_color"), tr("Background")},
        {QStringLiteral("surface_color"), tr("Panel / Cards")},
        {QStringLiteral("sidebar_color"), tr("Sidebar")},
        {QStringLiteral("header_color"), tr("Header")},
        {QStringLiteral("primary_color"), tr("Primary / Buttons")},
        {QStringLiteral("interactive_color"), tr("Interaction (tabs, sliders)")},
        {QStringLiteral("text_color"), tr("Text")},
    };
    auto *grid = new QGridLayout;
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setHorizontalSpacing(16);
    grid->setVerticalSpacing(8);
    grid->addWidget(caption(tr("Night")), 0, 1);
    grid->addWidget(caption(tr("Day")), 0, 2);
    int row = 1;
    for (const auto &[key, label] : colorKeys) {
        auto *name = new QLabel(label);
        name->setMinimumWidth(kLabelWidth);
        grid->addWidget(name, row, 0);
        int column = 1;
        for (const QString &mode : {QStringLiteral("night"), QStringLiteral("day")}) {
            const QString fullKey = mode + QLatin1Char('_') + key;
            auto *button = new QPushButton;
            button->setObjectName(QStringLiteral("colorSwatch"));
            button->setFixedSize(kSwatchWidth, 32);
            button->setCursor(Qt::PointingHandCursor);
            m_colorButtons.insert(fullKey, button);
            connect(button, &QPushButton::clicked, this, [this, fullKey, button] {
                const QColor initial(m_pendingColors.value(fullKey));
                const QColor picked =
                    QColorDialog::getColor(initial, this, tr("Choose colour"));
                if (!picked.isValid())
                    return;
                m_pendingColors.insert(fullKey, picked.name());
                button->setText(picked.name());
                button->setStyleSheet(colorButtonStyle(picked));
                markCustomPreset();
                updateContrastWarning();
            });
            grid->addWidget(button, row, column++);
        }
        ++row;
    }
    grid->setColumnStretch(3, 1);
    body->addLayout(grid);

    m_contrastLabel = caption(QString());
    body->addWidget(m_contrastLabel);

    finishPage(cards);
    return page;
}

QWidget *SettingsPage::buildDwrsColorPage()
{
    QVBoxLayout *cards = nullptr;
    QWidget *page = makePage(tr("DWRS colours"),
                             tr("How ratings are coloured in tables, on the pitch and on the "
                                "dashboard."), &cards);

    QVBoxLayout *body = nullptr;
    cards->addWidget(makeCard(tr("Colour scheme"), QString(), &body));
    QFormLayout *form = makeForm(body);
    m_dwrsSchemeCombo = sized(new QComboBox, kFieldWidth);
    addRow(form, tr("Scheme"), m_dwrsSchemeCombo);
    auto *saveScheme = new QPushButton(tr("Save as own scheme …"));
    saveScheme->setToolTip(tr("Own colour schemes are available in every save and survive "
                              "updates."));
    m_dwrsDeleteSchemeButton = new QPushButton(tr("Delete scheme"));
    m_dwrsDeleteSchemeButton->setEnabled(false);
    form->addRow(QString(), [&] {
        auto *w = new QWidget;
        w->setLayout(hbox({saveScheme, m_dwrsDeleteSchemeButton}));
        return w;
    }());
    addHint(form, tr("\"Original\" is the rainbow of earlier versions. \"Rarity\" colours in tiers "
                     "like items in role-playing games (Poor, Common, Uncommon, Rare, Epic, "
                     "Legendary). \"Colour-blind friendly\" stays distinguishable with red-green "
                     "colour blindness. Changing a colour or border below turns it into \"Custom\"; "
                     "\"Save as own scheme\" keeps it. The Analyzer picks light or dark text "
                     "automatically so it stays readable on every colour."));

    cards->addWidget(makeCard(tr("Bands and colours"),
                              tr("From which value a colour applies, separately for outfield players and goalkeepers."),
                              &body));
    m_dwrsSchemeEditor = new DwrsColorSchemeEditor;
    body->addWidget(m_dwrsSchemeEditor);
    body->addWidget(foldableHint(
        tr("A soft transition mixes the colours of neighbouring bands within this distance of the "
           "border, so that 71.5 and 72.5 no longer look completely different. Bands without fill "
           "are never mixed. Goalkeepers have their own borders because their rating uses a "
           "different basis.")));

    connect(m_dwrsSchemeCombo, &QComboBox::activated, this, [this] {
        const QString id = m_dwrsSchemeCombo->currentData().toString();
        if (id == QLatin1String("custom"))
            return;
        if (auto builtin = builtinDwrsColorScheme(id)) {
            m_dwrsSchemeEditor->setScheme(*builtin);
        } else {
            for (const auto &scheme : m_dwrsCustomSchemes)
                if (scheme.id == id)
                    m_dwrsSchemeEditor->setScheme(scheme);
        }
        fillDwrsSchemeCombo(id);
    });
    connect(m_dwrsSchemeEditor, &DwrsColorSchemeEditor::edited, this,
            [this] { fillDwrsSchemeCombo(QStringLiteral("custom")); });
    connect(saveScheme, &QPushButton::clicked, this, [this] {
        bool ok = false;
        const QString current = m_dwrsSchemeEditor->scheme().builtin
                                    ? tr("%1 (own)").arg(m_dwrsSchemeEditor->scheme().name)
                                    : (m_dwrsSchemeEditor->scheme().id == QLatin1String("custom")
                                           ? QString() : m_dwrsSchemeEditor->scheme().name);
        const QString name = QInputDialog::getText(this, tr("Own colour scheme"), tr("Name:"),
                                                   QLineEdit::Normal, current, &ok).trimmed();
        if (!ok || name.isEmpty())
            return;
        DwrsColorScheme scheme = m_dwrsSchemeEditor->scheme().editableCopy(QString(), name);
        scheme.id = QStringLiteral("own-%1").arg(QUuid::createUuid().toString(QUuid::Id128).left(12));
        bool replaced = false;
        for (auto &existing : m_dwrsCustomSchemes) {
            if (existing.name.compare(name, Qt::CaseInsensitive) == 0) {
                scheme.id = existing.id;
                existing = scheme;
                replaced = true;
            }
        }
        if (!replaced)
            m_dwrsCustomSchemes.append(scheme);
        QString error;
        if (!saveDwrsColorSchemes(m_context.paths().dwrsColorSchemesFile(), m_dwrsCustomSchemes, &error)) {
            QMessageBox::warning(this, tr("Own colour scheme"),
                                 tr("The colour scheme could not be saved: %1").arg(error));
            return;
        }
        m_dwrsSchemeEditor->setScheme(scheme);
        fillDwrsSchemeCombo(scheme.id);
    });
    connect(m_dwrsDeleteSchemeButton, &QPushButton::clicked, this, [this] {
        const QString id = m_dwrsSchemeCombo->currentData().toString();
        const auto it = std::find_if(m_dwrsCustomSchemes.begin(), m_dwrsCustomSchemes.end(),
                                     [&](const DwrsColorScheme &scheme) { return scheme.id == id; });
        if (it == m_dwrsCustomSchemes.end())
            return;
        if (QMessageBox::question(this, tr("Delete scheme"),
                                  tr("Delete the colour scheme \"%1\"?").arg(it->name))
            != QMessageBox::Yes)
            return;
        m_dwrsCustomSchemes.erase(it);
        QString error;
        saveDwrsColorSchemes(m_context.paths().dwrsColorSchemesFile(), m_dwrsCustomSchemes, &error);
        m_dwrsSchemeEditor->setScheme(*builtinDwrsColorScheme(originalDwrsColorSchemeId()));
        fillDwrsSchemeCombo(originalDwrsColorSchemeId());
    });

    finishPage(cards);
    return page;
}

void SettingsPage::fillDwrsSchemeCombo(const QString &selectId)
{
    const QSignalBlocker blocker(m_dwrsSchemeCombo);
    m_dwrsSchemeCombo->clear();
    for (const auto &scheme : builtinDwrsColorSchemes())
        m_dwrsSchemeCombo->addItem(scheme.name, scheme.id);
    if (!m_dwrsCustomSchemes.isEmpty())
        m_dwrsSchemeCombo->insertSeparator(m_dwrsSchemeCombo->count());
    for (const auto &scheme : m_dwrsCustomSchemes)
        m_dwrsSchemeCombo->addItem(scheme.name, scheme.id);
    if (selectId == QLatin1String("custom"))
        m_dwrsSchemeCombo->addItem(tr("Custom"), QStringLiteral("custom"));
    m_dwrsSchemeCombo->setCurrentIndex(std::max(0, m_dwrsSchemeCombo->findData(selectId)));
    const QString id = m_dwrsSchemeCombo->currentData().toString();
    m_dwrsDeleteSchemeButton->setEnabled(id.startsWith(QLatin1String("own-")));
}

void SettingsPage::updateGraphicsStatus()
{
    if (!m_graphicsStatus)
        return;
    const GraphicsLibrary &graphics = m_context.graphics();
    const QLocale locale;
    QString text;
    switch (graphics.state()) {
    case GraphicsLibrary::State::Off:
        text = m_graphicsCheck->isChecked()
                   ? tr("Will be read when you save.")
                   : QString();
        break;
    case GraphicsLibrary::State::Missing:
        text = tr("Folder not found or without graphics packs (config.xml): %1")
                   .arg(QDir::toNativeSeparators(graphics.folder()));
        break;
    case GraphicsLibrary::State::Indexing:
        text = tr("Reading graphics packs…");
        break;
    case GraphicsLibrary::State::Ready: {
        const GraphicsIndex::Stats stats = graphics.stats();
        text = tr("%1 portraits and %2 club crests found.")
                   .arg(locale.toString(stats.portraits), locale.toString(stats.clubLogos));
        if (stats.portraits == 0 && stats.clubLogos == 0)
            text = tr("No portraits or crests found. Are the packs with their "
                      "config.xml in this folder?");
        break;
    }
    }
    m_graphicsStatus->setText(text);
    m_graphicsStatus->setVisible(!text.isEmpty());

    const quint32 id = GraphicsIndex::parseId(m_clubFmIdEdit->text());
    const QPixmap crest = graphics.clubLogo(id, m_graphicsCrestPreview->width());
    m_graphicsCrestPreview->setPixmap(crest);
    m_graphicsCrestPreview->setToolTip(
        crest.isNull() && id != 0 && graphics.isReady()
            ? tr("There is no crest for this club ID in the folder.")
            : QString());
}

void SettingsPage::chooseLogo()
{
    const QString source = QFileDialog::getOpenFileName(
        this, tr("Choose club logo"), QString(),
        tr("Images (*.png *.jpg *.jpeg *.bmp);;All files (*)"));
    if (source.isEmpty())
        return;

    QPixmap pixmap;
    if (!pixmap.load(source)) {
        QMessageBox::warning(this, tr("Club logo"),
                             tr("The file could not be loaded as an image."));
        return;
    }

    // Stored inside the save's profile: duplicates and backups carry it
    // along, and the original file can move freely.
    QString error;
    if (!m_context.setProfileImage(AppContext::ProfileImage::ClubLogo, pngBytes(pixmap), &error)) {
        QMessageBox::warning(this, tr("Club logo"),
                             tr("The logo could not be saved.\n%1").arg(error));
        return;
    }
    updateLogoPreview();
    m_context.notifySettingsChanged(); // refreshes the header
}

void SettingsPage::removeLogo()
{
    QString error;
    if (!m_context.setProfileImage(AppContext::ProfileImage::ClubLogo, {}, &error))
        QMessageBox::warning(this, tr("Club logo"),
                             tr("The logo could not be removed.\n%1").arg(error));
    updateLogoPreview();
    m_context.notifySettingsChanged();
}

void SettingsPage::updateLogoPreview()
{
    QPixmap pixmap;
    if (pixmap.loadFromData(m_context.profileImage(AppContext::ProfileImage::ClubLogo))) {
        m_logoPreview->setPixmap(
            pixmap.scaled(m_logoPreview->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        m_logoRemoveButton->setEnabled(true);
    } else {
        m_logoPreview->setPixmap(QPixmap());
        m_logoPreview->setText(tr("(no logo)"));
        m_logoPreview->setStyleSheet(QStringLiteral("color: rgba(128,128,128,0.8);"));
        m_logoRemoveButton->setEnabled(false);
    }
}

void SettingsPage::chooseFlag()
{
    const QString source = QFileDialog::getOpenFileName(
        this, tr("Choose national flag"), QString(),
        tr("Images (*.png *.jpg *.jpeg *.bmp);;All files (*)"));
    if (source.isEmpty())
        return;

    QPixmap pixmap;
    if (!pixmap.load(source)) {
        QMessageBox::warning(this, tr("National flag"),
                             tr("The file could not be loaded as an image."));
        return;
    }

    QString error;
    if (!m_context.setProfileImage(AppContext::ProfileImage::NationalFlag, pngBytes(pixmap),
                                   &error)) {
        QMessageBox::warning(this, tr("National flag"),
                             tr("The flag could not be saved.\n%1").arg(error));
        return;
    }
    updateFlagPreview();
    m_context.notifySettingsChanged(); // refreshes the header
}

void SettingsPage::removeFlag()
{
    QString error;
    if (!m_context.setProfileImage(AppContext::ProfileImage::NationalFlag, {}, &error))
        QMessageBox::warning(this, tr("National flag"),
                             tr("The flag could not be removed.\n%1").arg(error));
    updateFlagPreview();
    m_context.notifySettingsChanged();
}

void SettingsPage::updateFlagPreview()
{
    QPixmap pixmap;
    if (pixmap.loadFromData(m_context.profileImage(AppContext::ProfileImage::NationalFlag))) {
        m_flagPreview->setPixmap(
            pixmap.scaled(m_flagPreview->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        m_flagRemoveButton->setEnabled(true);
    } else {
        m_flagPreview->setPixmap(QPixmap());
        m_flagPreview->setText(tr("(no flag)"));
        m_flagPreview->setStyleSheet(QStringLiteral("color: rgba(128,128,128,0.8);"));
        m_flagRemoveButton->setEnabled(false);
    }
}
void SettingsPage::fillPresetCombo()
{
    QSignalBlocker blocker(m_presetCombo);
    m_presetCombo->clear();

    struct Entry {
        QString league;
        QString name;
        QString id;
    };
    QList<Entry> entries;
    for (const ClubTheme &preset : clubThemes())
        entries.append({preset.league, preset.displayName, preset.id});
    const QString customLeague = tr("Custom", "league");
    for (const ColorTemplate &own : m_templates->templates()) {
        entries.append({own.league.isEmpty() ? customLeague : own.league,
                        tr("%1 (own)", "league").arg(own.name), own.id});
    }
    // Neutral first (empty league), leagues alphabetically, "Custom" last.
    std::stable_sort(entries.begin(), entries.end(), [&](const Entry &a, const Entry &b) {
        const auto rank = [&](const Entry &e) {
            return e.league.isEmpty() ? 0 : (e.league == customLeague ? 2 : 1);
        };
        if (rank(a) != rank(b))
            return rank(a) < rank(b);
        const int league = QString::localeAwareCompare(a.league, b.league);
        if (league != 0)
            return league < 0;
        return QString::localeAwareCompare(a.name, b.name) < 0;
    });

    // Grouped by league: a disabled league caption above its entries.
    QString league;
    for (const Entry &entry : std::as_const(entries)) {
        if (entry.league != league) {
            league = entry.league;
            m_presetCombo->insertSeparator(m_presetCombo->count());
            m_presetCombo->addItem(QStringLiteral("— %1 —").arg(league));
            if (auto *model = qobject_cast<QStandardItemModel *>(m_presetCombo->model()))
                model->item(m_presetCombo->count() - 1)->setEnabled(false);
        }
        m_presetCombo->addItem(entry.name, entry.id);
    }
    m_presetCombo->insertSeparator(m_presetCombo->count());
    m_presetCombo->addItem(tr("Custom (not saved)"), QStringLiteral("custom"));
}

void SettingsPage::selectPresetInCombo(const QString &presetId)
{
    QSignalBlocker blocker(m_presetCombo);
    const int index = m_presetCombo->findData(presetId);
    m_presetCombo->setCurrentIndex(index >= 0 ? index
                                              : m_presetCombo->findData(QStringLiteral("custom")));
    if (m_deleteTemplateButton)
        m_deleteTemplateButton->setEnabled(ColorTemplateStore::isTemplateId(
            m_presetCombo->currentData().toString()));
}

void SettingsPage::saveColorTemplate()
{
    QDialog dialog(this);
    dialog.setWindowTitle(tr("Save own color template"));
    auto *form = new QFormLayout(&dialog);
    auto *nameEdit = new QLineEdit(&dialog);
    if (const ColorTemplate *current = m_templates->find(m_pendingPreset))
        nameEdit->setText(current->name);
    auto *leagueCombo = new QComboBox(&dialog);
    leagueCombo->setEditable(true);
    leagueCombo->addItem(tr("Custom", "league"), QString());
    QStringList leagues;
    for (const ClubTheme &preset : clubThemes()) {
        if (!preset.league.isEmpty() && !leagues.contains(preset.league))
            leagues << preset.league;
    }
    for (const QString &own : m_templates->leagues()) {
        if (!leagues.contains(own))
            leagues << own;
    }
    std::sort(leagues.begin(), leagues.end(), [](const QString &a, const QString &b) {
        return QString::localeAwareCompare(a, b) < 0;
    });
    for (const QString &league : std::as_const(leagues))
        leagueCombo->addItem(league, league);
    if (const ColorTemplate *current = m_templates->find(m_pendingPreset)) {
        const int index = leagueCombo->findData(current->league);
        if (index >= 0)
            leagueCombo->setCurrentIndex(index);
    }
    form->addRow(tr("Name:"), nameEdit);
    form->addRow(tr("League:"), leagueCombo);
    auto *hint = new QLabel(tr("A league files the template with the clubs of that league. "
                               "\"Custom\" collects templates without a league. The same "
                               "name in the same league replaces the template."),
                            &dialog);
    hint->setWordWrap(true);
    hint->setObjectName(QStringLiteral("kpiCaption"));
    form->addRow(hint);
    auto *buttons =
        new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    connect(nameEdit, &QLineEdit::textChanged, &dialog, [buttons](const QString &text) {
        buttons->button(QDialogButtonBox::Save)->setEnabled(!text.trimmed().isEmpty());
    });
    buttons->button(QDialogButtonBox::Save)->setEnabled(!nameEdit->text().trimmed().isEmpty());
    if (dialog.exec() != QDialog::Accepted)
        return;

    // Typed league text that matches no entry: use it as a new league.
    QString league = leagueCombo->currentText().trimmed();
    if (league == tr("Custom", "league"))
        league.clear();
    const QString id = m_templates->save(nameEdit->text(), league, m_pendingColors);
    if (id.isEmpty()) {
        QMessageBox::critical(this, tr("Color template"),
                              tr("The template could not be saved.\n\n%1")
                                  .arg(m_templates->lastError()));
        return;
    }
    m_pendingPreset = id;
    fillPresetCombo();
    selectPresetInCombo(id);
}

void SettingsPage::deleteColorTemplate()
{
    const QString id = m_presetCombo->currentData().toString();
    const ColorTemplate *entry = m_templates->find(id);
    if (!entry)
        return;
    if (QMessageBox::question(this, tr("Delete color template"),
                              tr("Delete your template \"%1\"? Saves that use it keep "
                                 "their colors.")
                                  .arg(entry->name))
        != QMessageBox::Yes)
        return;
    if (!m_templates->remove(id)) {
        QMessageBox::critical(this, tr("Color template"),
                              tr("The template could not be deleted.\n\n%1")
                                  .arg(m_templates->lastError()));
        return;
    }
    // The colors stay; they are just no longer a named template.
    m_pendingPreset = QStringLiteral("custom");
    fillPresetCombo();
    selectPresetInCombo(m_pendingPreset);
}

void SettingsPage::applyPresetToPending(const QString &presetId)
{
    QHash<QString, QString> preset = presetThemeSettings(presetId);
    if (const ColorTemplate *own = m_templates->find(presetId))
        preset = own->colors;
    for (auto it = m_colorButtons.begin(); it != m_colorButtons.end(); ++it) {
        const QString value = preset.value(it.key());
        if (value.isEmpty())
            continue;
        m_pendingColors.insert(it.key(), value);
        it.value()->setText(value);
        it.value()->setStyleSheet(colorButtonStyle(QColor(value)));
    }
    m_pendingPreset = presetId;
    updateContrastWarning();
}

void SettingsPage::markCustomPreset()
{
    m_pendingPreset = QStringLiteral("custom");
    selectPresetInCombo(m_pendingPreset);
}

QWidget *SettingsPage::buildDatabasePage()
{
    QVBoxLayout *cards = nullptr;
    QWidget *page = makePage(tr("Saves"),
                             tr("Switch, create or take over saves. These actions apply "
                                "immediately."),
                             &cards);

    QVBoxLayout *body = nullptr;
    cards->addWidget(makeCard(tr("Active save"), QString(), &body));
    m_dbCombo = sized(new QComboBox, kFieldWidth);
    auto *switchButton = new QPushButton(tr("Switch"));
    body->addLayout(hbox({m_dbCombo, switchButton}));

    connect(switchButton, &QPushButton::clicked, this, [this] {
        const QString name = m_dbCombo->currentText();
        if (name.isEmpty() || name == m_context.currentDbName())
            return;
        QString error;
        if (!m_context.openDatabase(name, &error))
            QMessageBox::critical(this, tr("Database"), error);
    });

    auto *createButton = new QPushButton(tr("New save …"));
    auto *migrateButton = new QPushButton(tr("Import legacy database …"));
    body->addLayout(hbox({createButton, migrateButton}));

    connect(createButton, &QPushButton::clicked, this, [this] {
        NewSaveWizard wizard(m_context, this);
        wizard.exec();
        refresh();
    });
    connect(migrateButton, &QPushButton::clicked, this, [this] {
        MigrationWizard wizard(m_context, this);
        wizard.exec();
        refresh();
        if (!wizard.migratedDbName().isEmpty()
            && QMessageBox::question(this, tr("Import"),
                                     tr("Activate imported database '%1' now?")
                                         .arg(wizard.migratedDbName()))
                   == QMessageBox::Yes) {
            QString error;
            if (!m_context.openDatabase(wizard.migratedDbName(), &error))
                QMessageBox::critical(this, tr("Database"), error);
            refresh();
        }
    });

    cards->addWidget(makeCard(tr("Startup"), QString(), &body));
    auto *autoOpen =
        new QCheckBox(tr("Always open the last used save at startup"));
    autoOpen->setChecked(m_context.config().autoOpenLastDatabase());
    connect(autoOpen, &QCheckBox::toggled, this,
            [this](bool on) { m_context.config().setAutoOpenLastDatabase(on); });
    body->addWidget(autoOpen);
    body->addWidget(foldableHint(
        tr("Unticked, the start screen with your saves appears at startup. Ticked, you "
           "can still bring it up by holding Shift while the app starts.")));
    m_autoOpenCheck = autoOpen;

    cards->addWidget(makeCard(tr("Updates"), QString(), &body));
    m_updateCheckBox = new QCheckBox(tr("Check for new versions at startup"));
    m_updateTestBuildsBox = new QCheckBox(tr("Include test versions"));
    m_updateTestBuildsBox->setToolTip(
        tr("Test versions come before a release, for trying out new features. They can "
           "still contain errors."));
    connect(m_updateCheckBox, &QCheckBox::toggled, this,
            [this](bool on) { m_context.paths().setUpdateCheckEnabled(on); });
    connect(m_updateTestBuildsBox, &QCheckBox::toggled, this,
            [this](bool on) { m_context.paths().setUpdateIncludesTestBuilds(on); });
    m_whatsNewBox = new QCheckBox(tr("Show what's new after an update"));
    m_whatsNewBox->setToolTip(tr("Once, at the first start of a new version, in the language of "
                                 "the app. Works without the update check."));
    connect(m_whatsNewBox, &QCheckBox::toggled, this,
            [this](bool on) { m_context.paths().setShowWhatsNew(on); });
    body->addWidget(m_updateCheckBox);
    body->addWidget(m_updateTestBuildsBox);
    body->addWidget(m_whatsNewBox);
    m_updateNowButton = new QPushButton(tr("Check now"));
    m_updateStatus = caption(QString());
    m_updateStatus->setWordWrap(true);
    {
        auto *row = new QHBoxLayout;
        row->setContentsMargins(0, 0, 0, 0);
        row->setSpacing(12);
        row->addWidget(m_updateNowButton);
        row->addWidget(m_updateStatus, 1);
        body->addLayout(row);
    }
    connect(m_updateNowButton, &QPushButton::clicked, this, &SettingsPage::checkForUpdatesNow);
    body->addWidget(foldableHint(
        tr("The check only asks GitHub for the latest version number and its release notes. "
           "No data about you, your saves or your players is sent. A new version is shown "
           "as a hint with its changes and a download button that opens the release page; "
           "nothing is installed automatically. Without the check the app makes no "
           "connection to the internet.")));

    cards->addWidget(makeCard(tr("Data folder"), QString(), &body));
    auto *pathInfo = new QLabel(QDir::toNativeSeparators(m_context.paths().dataDir()));
    pathInfo->setTextInteractionFlags(Qt::TextSelectableByMouse);
    pathInfo->setWordWrap(true);
    body->addWidget(pathInfo);
    body->addWidget(caption(tr("Can be changed in bootstrap.ini.")));

    finishPage(cards);
    return page;
}


void SettingsPage::showLastUpdateCheck()
{
    const QDateTime last = m_context.paths().lastUpdateCheck();
    m_updateStatus->setText(
        last.isValid() ? tr("Version %1 · last checked %2")
                             .arg(appVersion(), QLocale().toString(last, QLocale::ShortFormat))
                       : tr("Version %1").arg(appVersion()));
}

void SettingsPage::checkForUpdatesNow()
{
    if (!m_updateChecker) {
        m_updateChecker = new UpdateChecker(m_context.paths(), this);
        connect(m_updateChecker, &UpdateChecker::finished, this,
                [this](const UpdateChecker::Result &result) {
                    m_updateNowButton->setEnabled(true);
                    switch (result.outcome) {
                    case UpdateChecker::Outcome::NewVersion: {
                        m_updateStatus->setText(
                            tr("Version %1 is available.").arg(result.release.version));
                        UpdateDialog dialog(result.release, m_context.paths(), this);
                        dialog.exec();
                        break;
                    }
                    case UpdateChecker::Outcome::UpToDate:
                        m_updateStatus->setText(
                            tr("You are using the latest version (%1).").arg(appVersion()));
                        break;
                    case UpdateChecker::Outcome::Failed:
                        m_updateStatus->setText(
                            tr("GitHub could not be reached. Please try again later."));
                        break;
                    }
                });
    }
    m_updateNowButton->setEnabled(false);
    m_updateStatus->setText(tr("Checking …"));
    m_updateChecker->check();
}

void SettingsPage::updateActiveRatingProfile()
{
    if (!m_activeRatingLabel)
        return;
    const QString id = m_context.activeRatingProfileId();
    QString text = id.isEmpty() ? tr("No profile active.") : tr("Active: %1").arg(m_context.activeRatingProfileName());
    m_activeRatingLabel->setText(text);
    if (m_ratingProfileEditor)
        m_ratingProfileEditor->setActiveProfile(id);
}

bool SettingsPage::confirmLeave()
{
    return !m_ratingProfileEditor || m_ratingProfileEditor->confirmDiscard();
}

void SettingsPage::refresh()
{
    if (m_ratingProfileEditor) m_ratingProfileEditor->setGame(m_context.fmVersionId());
    updateActiveRatingProfile();
    refreshPersonalities();
    AppConfig &config = m_context.config();

    // --- Club tab ---
    const int versionIndex = m_fmVersionCombo->findData(m_context.fmVersionId());
    m_fmVersionCombo->setCurrentIndex(versionIndex >= 0 ? versionIndex : 0);
    // Roles, ratings and history refer to the version's roles once players exist.
    const bool versionLocked = m_context.store().size() > 0;
    m_fmVersionCombo->setEnabled(!versionLocked);
    m_fmVersionCombo->setToolTip(
        versionLocked ? tr("The save contains players. Please create a new save for a "
                           "different version.")
                      : QString());
    m_importDirEdit->setText(QDir::toNativeSeparators(config.htmlExportDir()));
    m_importDirEdit->setPlaceholderText(
        QDir::toNativeSeparators(AppConfig::defaultHtmlExportDir(m_context.fmVersionId())));
    m_graphicsCheck->setChecked(config.graphicsEnabled());
    m_graphicsBody->setVisible(config.graphicsEnabled());
    m_attributeMaskingCheck->setChecked(config.attributeMasking());
    m_hiddenAttributesCheck->setChecked(config.hiddenAttributes());
    {
        const int index = m_gameLanguageCombo->findData(config.gameLanguage());
        m_gameLanguageCombo->setCurrentIndex(index < 0 ? 0 : index);
    }
    {
        const ImportHistory::SeasonStart start = ImportHistory::seasonStartOf(m_context.database());
        m_seasonStartEdit->setDate(QDate(2001, start.month, start.day));
    }
    m_historyAllCheck->setChecked(
        m_context.database().setting(QString::fromLatin1(ImportHistory::kAllPlayersSetting))
        == QLatin1String("1"));
    m_liveSaveCheck->setChecked(config.liveSaveEnabled());
    m_liveSaveEdit->setText(QDir::toNativeSeparators(config.liveSavePath()));
    m_graphicsDirEdit->setText(QDir::toNativeSeparators(config.graphicsDir()));
    m_graphicsDirEdit->setPlaceholderText(
        QDir::toNativeSeparators(AppConfig::defaultGraphicsDir(m_context.fmVersionId())));
    m_clubFmIdEdit->setText(m_context.database().setting(QStringLiteral("club_fm_id")));
    updateGraphicsStatus();

    QSet<QString> clubSet;
    for (const Player &player : m_context.store().players()) {
        if (!player.club.isEmpty())
            clubSet.insert(player.club);
    }
    QStringList clubs(clubSet.cbegin(), clubSet.cend());
    std::sort(clubs.begin(), clubs.end());
    const auto fillClubCombo = [&clubs](QComboBox *combo, const QString &current) {
        combo->clear();
        combo->addItem(QString());
        combo->addItems(clubs);
        if (!current.isEmpty())
            combo->setCurrentText(current);
    };
    fillClubCombo(m_userClubCombo, m_context.userClub());
    fillClubCombo(m_secondClubCombo, m_context.secondTeamClub());
    m_clubCountryEdit->setText(
        m_context.database().setting(QStringLiteral("club_country_code")));
    m_fullClubNameEdit->setText(
        m_context.database().setting(QStringLiteral("full_club_name")));
    m_stadiumEdit->setText(m_context.database().setting(QStringLiteral("stadium_name")));
    updateLogoPreview();
    updateFlagPreview();

    QStringList tactics = m_context.definitions().tacticNames();
    std::sort(tactics.begin(), tactics.end());
    const auto fillTacticCombo = [&tactics](QComboBox *combo, const QString &current) {
        combo->clear();
        combo->addItem(QString());
        combo->addItems(tactics);
        if (!current.isEmpty())
            combo->setCurrentText(current);
    };
    fillTacticCombo(m_favTactic1Combo,
                    m_context.database().setting(QStringLiteral("favorite_tactic_1")));
    fillTacticCombo(m_favTactic2Combo,
                    m_context.database().setting(QStringLiteral("favorite_tactic_2")));

    // Rule sets exist per FM version; hide the group when there are none.
    const QString fmVersion = m_context.fmVersionId();
    const auto leagues = Registration::leagueRulesFor(fmVersion);
    const bool uefaAvailable = Registration::uefaRulesFor(fmVersion);
    const Registration::Settings registration = m_context.registrationSettings();
    m_registrationCard->setVisible(!leagues.isEmpty() || uefaAvailable);
    m_registrationUnavailable->setVisible(leagues.isEmpty() && !uefaAvailable);
    m_registrationLeagueCombo->clear();
    m_registrationLeagueCombo->addItem(tr("Default (no restriction)"),
                                       Registration::leagueRulesKey(Registration::LeagueRules::None));
    for (const Registration::LeagueRules league : leagues) {
        m_registrationLeagueCombo->addItem(Registration::leagueDisplayName(league),
                                           Registration::leagueRulesKey(league));
    }
    m_registrationLeagueCombo->setCurrentIndex(std::max(
        0, m_registrationLeagueCombo->findData(Registration::leagueRulesKey(registration.league))));
    m_registrationUefaCheck->setEnabled(uefaAvailable);
    m_registrationUefaCheck->setChecked(registration.uefa);
    m_registrationMinGkSpin->setValue(registration.minGoalkeepers);

    m_natNameEdit->setText(m_context.nationalTeamName());
    m_natCodeEdit->setText(m_context.nationalTeamCode());
    const int natAge = m_context.nationalTeamAgeLimit();
    m_natAgeSpin->setValue(natAge > 0 ? natAge : 99);
    fillTacticCombo(m_natFav1Combo,
                    m_context.database().setting(QStringLiteral("national_fav_tactic_1")));
    fillTacticCombo(m_natFav2Combo,
                    m_context.database().setting(QStringLiteral("national_fav_tactic_2")));

    const auto analysisSettings = [&config] {
        auto values = config.profileValues();
        for (auto it = values.begin(); it != values.end(); ) {
            if (it.key().startsWith(QLatin1String("ThemeSettings/")))
                it = values.erase(it);
            else
                ++it;
        }
        return values;
    };
    const auto beforeAnalysis = analysisSettings();
    const QString weightsVersion = m_context.fmVersionId();
    m_weightsVersionLabel->setText(tr("Weights for %1 saves.")
                                       .arg(fmDataVersion(weightsVersion).displayName));
    for (auto it = m_weightSpins.begin(); it != m_weightSpins.end(); ++it)
        it.value()->setValue(config.weight(weightsVersion, it.key()));
    for (auto it = m_gkWeightSpins.begin(); it != m_gkWeightSpins.end(); ++it)
        it.value()->setValue(config.gkWeight(weightsVersion, it.key()));
    m_keyMultSpin->setValue(config.roleMultiplier(QStringLiteral("key")));
    m_prefMultSpin->setValue(config.roleMultiplier(QStringLiteral("preferable")));
    for (auto it = m_aptSpins.begin(); it != m_aptSpins.end(); ++it)
        it.value()->setValue(config.aptWeight(it.key()));

    m_outfielderAgeSpin->setValue(config.ageThreshold(QStringLiteral("outfielder")));
    m_goalkeeperAgeSpin->setValue(config.ageThreshold(QStringLiteral("goalkeeper")));
    m_naturalPosSpin->setValue(config.selectionBonus(QStringLiteral("natural_position")));
    m_ipShareSpin->setValue(config.ipSharePercent());
    m_bridgeToleranceSpin->setValue(config.bridgeTolerance());
    m_offPositionSpin->setValue(config.offPositionFactor());
    m_tieToleranceSpin->setValue(config.familiarityTieTolerance());
    {
        const SideSwitch::Rules rules = config.sideSwitchRules();
        for (int line = 0; line < SideSwitch::kLineCount; ++line) {
            const QSignalBlocker a(m_sideLeftRightChecks[line]);
            const QSignalBlocker b(m_sideCentreChecks[line]);
            m_sideLeftRightChecks[line]->setChecked(rules.leftRight[size_t(line)]);
            m_sideCentreChecks[line]->setChecked(rules.centreSide[size_t(line)]);
        }
        updateSideLevelFromChecks();
    }
    {
        const PositionFamiliarity::Curve curve = config.familiarityCurve();
        m_familiarityFullSpin->setValue(curve.full);
        m_familiarityLowestSpin->setValue(curve.lowest);
        m_familiarityFactorSpin->setValue(curve.lowestFactor);
        m_familiarityShapeSpin->setValue(curve.shape);
        updateFamiliarityPreview();
    }
    m_maxDepthRolesSpin->setValue(
        config.squadManagementSetting(QStringLiteral("max_roles_per_depth_player")));
    m_minLoanTalentSpin->setValue(
        config.squadManagementSetting(QStringLiteral("min_loan_talent_score")));
    m_minLoanAgeSpin->setValue(config.squadManagementSetting(QStringLiteral("min_loan_age")));
    m_youthLoanOverAgeSpin->setValue(
        config.squadManagementSetting(QStringLiteral("youth_loan_over_age")));
    m_displacementSpin->setValue(
        config.gapAnalysisSetting(QStringLiteral("displacement_threshold")));
    m_dropoffSpin->setValue(config.gapAnalysisSetting(QStringLiteral("dropoff_threshold")));
    m_wrongSideSpin->setValue(config.gapAnalysisSetting(QStringLiteral("wrong_side_penalty")));
    m_retirementAgeSpin->setValue(config.freshnessSetting(QStringLiteral("retirement_age")));
    m_staleUploadsSpin->setValue(config.freshnessSetting(QStringLiteral("stale_after_full_uploads")));
    m_trainingEditor->setProfile(trainingProfile(m_context),
                                 TrainingAdvice::standardProfile(trainingWindows(m_context)));

    const auto themeSettings = config.themeSettings();
    m_modeCombo->setCurrentIndex(
        themeSettings.value(QStringLiteral("current_mode")) == QLatin1String("day") ? 1 : 0);
    m_pendingPreset = themeSettings.value(QStringLiteral("theme_preset"),
                                          QStringLiteral("custom"));
    m_templates->load(); // another save's settings page may have added one
    fillPresetCombo();
    selectPresetInCombo(m_pendingPreset);
    {
        QSignalBlocker blocker(m_headerStyleCombo);
        const int style = m_headerStyleCombo->findData(
            themeSettings.value(QStringLiteral("header_style"), QStringLiteral("gradient")));
        m_headerStyleCombo->setCurrentIndex(std::max(0, style));
    }
    m_watermarkCheck->setChecked(
        themeSettings.value(QStringLiteral("header_crest_watermark"), QStringLiteral("true"))
        != QLatin1String("false"));
    m_dwrsCustomSchemes = loadDwrsColorSchemes(m_context.paths().dwrsColorSchemesFile(), nullptr);
    const DwrsColorScheme dwrsScheme = m_context.resolveDwrsColorScheme(themeSettings);
    m_dwrsSchemeEditor->setScheme(dwrsScheme);
    fillDwrsSchemeCombo(dwrsScheme.id);
    m_watermarkCheck->setEnabled(m_headerStyleCombo->currentData().toString()
                                 != QLatin1String("solid"));
    m_pendingColors.clear();
    for (auto it = m_colorButtons.begin(); it != m_colorButtons.end(); ++it) {
        const QString value = themeSettings.value(it.key());
        m_pendingColors.insert(it.key(), value);
        it.value()->setText(value);
        it.value()->setStyleSheet(colorButtonStyle(QColor(value)));
    }
    updateContrastWarning();

    {
        QSignalBlocker blocker(m_autoOpenCheck);
        m_autoOpenCheck->setChecked(m_context.config().autoOpenLastDatabase());
    }
    {
        QSignalBlocker blockUpdates(m_updateCheckBox);
        QSignalBlocker blockTestBuilds(m_updateTestBuildsBox);
        m_updateCheckBox->setChecked(m_context.paths().updateCheckEnabled());
        m_updateTestBuildsBox->setChecked(m_context.paths().updateIncludesTestBuilds());
        QSignalBlocker blockWhatsNew(m_whatsNewBox);
        m_whatsNewBox->setChecked(m_context.paths().showWhatsNew());
    }
    if (!m_updateChecker || !m_updateChecker->isRunning())
        showLastUpdateCheck();
    m_dbCombo->clear();
    m_dbCombo->addItems(m_context.availableDatabases());
    m_dbCombo->setCurrentText(m_context.currentDbName());
    m_footerScope->setText(tr("Applies to the save “%1”").arg(m_context.currentDbName()));
}

void SettingsPage::updateContrastWarning()
{
    QStringList warnings;
    for (const QString &mode : {QStringLiteral("night"), QStringLiteral("day")}) {
        const QColor text(m_pendingColors.value(mode + QStringLiteral("_text_color")));
        const QColor bg(m_pendingColors.value(mode + QStringLiteral("_background_color")));
        if (text.isValid() && bg.isValid()) {
            const double ratio = contrastRatio(text, bg);
            if (ratio < 4.5) {
                warnings << tr("%1: text/background contrast only %2:1 (WCAG recommends at least 4.5:1)")
                                .arg(mode == QLatin1String("night") ? tr("Night") : tr("Day"))
                                .arg(ratio, 0, 'f', 1);
            }
        }
    }
    m_contrastLabel->setText(warnings.isEmpty() ? tr("Text/background contrast OK")
                                                : warnings.join(QLatin1Char('\n')));
}

void SettingsPage::saveAll()
{
    AppConfig &config = m_context.config();

    // The weight spins show the version the page was refreshed for; a version
    // switch below must not redirect them to the new one.
    const auto analysisSettings = [&config] {
        auto values = config.profileValues();
        for (auto it = values.begin(); it != values.end(); ) {
            if (it.key().startsWith(QLatin1String("ThemeSettings/")))
                it = values.erase(it);
            else
                ++it;
        }
        return values;
    };
    const auto beforeAnalysis = analysisSettings();
    const QString weightsVersion = m_context.fmVersionId();
    QString versionError;
    if (!m_context.setFmVersion(m_fmVersionCombo->currentData().toString(), &versionError))
        QMessageBox::warning(this, tr("Football Manager Version"), versionError);

    // Everything below belongs to the open save's profile and is written as
    // one transaction: either all of it reaches the save, or nothing does.
    AppConfig::Transaction transaction(config);
    Database &db = m_context.database();
    bool clubSettingsOk = transaction.isActive();
    bool clubChanged = false;
    const auto saveSetting = [&db, &clubSettingsOk, &clubChanged](const QString &key, const QString &value) {
        if (!clubSettingsOk)
            return;
        if (db.setting(key) == value)
            return;
        clubChanged = true;
        clubSettingsOk = value.isEmpty() ? db.removeSetting(key) : db.setSetting(key, value);
    };

    // --- Club tab (per-database settings) ---
    config.setHtmlExportDir(m_importDirEdit->text().trimmed());
    config.setGraphicsEnabled(m_graphicsCheck->isChecked());
    config.setAttributeMasking(m_attributeMaskingCheck->isChecked());
    const bool hiddenBefore = config.hiddenAttributes();
    const bool hiddenNow = m_hiddenAttributesCheck->isChecked();
    config.setHiddenAttributes(hiddenNow);
    Fm27SaveImport::setHiddenAttributes(hiddenNow);
    const bool clearHidden = hiddenBefore && !hiddenNow;
    config.setGameLanguage(m_gameLanguageCombo->currentData().toString());
    {
        // A different save (or masking or hidden attributes switched) is read in afresh.
        const QString livePath = QDir::fromNativeSeparators(m_liveSaveEdit->text().trimmed());
        if (livePath != config.liveSavePath() || !config.liveSaveEnabled() || hiddenBefore != hiddenNow)
            config.setLiveSaveLastModified(0);
        config.setLiveSavePath(livePath);
        config.setLiveSaveEnabled(m_liveSaveCheck->isChecked() && !livePath.isEmpty());
    }
    config.setGraphicsDir(QDir::fromNativeSeparators(m_graphicsDirEdit->text().trimmed()));
    saveSetting(QStringLiteral("club_fm_id"), m_clubFmIdEdit->text().trimmed());
    {
        const QDate d = m_seasonStartEdit->date();
        const ImportHistory::SeasonStart start{d.month(), d.day()};
        // The default is no row, so a save keeps following the default.
        saveSetting(QString::fromLatin1(ImportHistory::kSeasonStartSetting),
                    start == ImportHistory::SeasonStart{} ? QString()
                                                          : ImportHistory::seasonStartText(start));
    }
    saveSetting(QString::fromLatin1(ImportHistory::kAllPlayersSetting),
                m_historyAllCheck->isChecked() ? QStringLiteral("1") : QString());
    saveSetting(QStringLiteral("user_club"), m_userClubCombo->currentText());
    saveSetting(QStringLiteral("second_team_club"), m_secondClubCombo->currentText());
    saveSetting(QStringLiteral("club_country_code"),
                m_clubCountryEdit->text().trimmed().toUpper());
    saveSetting(QStringLiteral("full_club_name"), m_fullClubNameEdit->text().trimmed());
    saveSetting(QStringLiteral("stadium_name"), m_stadiumEdit->text().trimmed());
    saveSetting(QStringLiteral("favorite_tactic_1"), m_favTactic1Combo->currentText());
    saveSetting(QStringLiteral("favorite_tactic_2"), m_favTactic2Combo->currentText());
    const QString leagueKey = m_registrationLeagueCombo->currentData().toString();
    saveSetting(QStringLiteral("registration_league"),
                leagueKey == Registration::leagueRulesKey(Registration::LeagueRules::None)
                    ? QString()
                    : leagueKey);
    saveSetting(QStringLiteral("registration_uefa"),
                m_registrationUefaCheck->isChecked() ? QStringLiteral("true") : QString());
    saveSetting(QStringLiteral("registration_min_goalkeepers"),
                QString::number(m_registrationMinGkSpin->value()));
    saveSetting(QStringLiteral("national_team_name"), m_natNameEdit->text().trimmed());
    saveSetting(QStringLiteral("national_team_country_code"),
                m_natCodeEdit->text().trimmed().toUpper());
    saveSetting(QStringLiteral("national_team_age_limit"),
                QString::number(m_natAgeSpin->value()));
    saveSetting(QStringLiteral("national_fav_tactic_1"), m_natFav1Combo->currentText());
    saveSetting(QStringLiteral("national_fav_tactic_2"), m_natFav2Combo->currentText());

    // Detect whether any DWRS-relevant weight actually changed.
    bool weightsChanged = false;
    const auto noteChange = [&](double oldValue, double newValue) {
        if (!qFuzzyCompare(oldValue + 1.0, newValue + 1.0))
            weightsChanged = true;
    };

    for (auto it = m_weightSpins.begin(); it != m_weightSpins.end(); ++it) {
        noteChange(config.weight(weightsVersion, it.key()), it.value()->value());
        config.setWeight(weightsVersion, it.key(), it.value()->value());
    }
    for (auto it = m_gkWeightSpins.begin(); it != m_gkWeightSpins.end(); ++it) {
        noteChange(config.gkWeight(weightsVersion, it.key()), it.value()->value());
        config.setGkWeight(weightsVersion, it.key(), it.value()->value());
    }
    noteChange(config.roleMultiplier(QStringLiteral("key")), m_keyMultSpin->value());
    config.setRoleMultiplier(QStringLiteral("key"), m_keyMultSpin->value());
    noteChange(config.roleMultiplier(QStringLiteral("preferable")), m_prefMultSpin->value());
    config.setRoleMultiplier(QStringLiteral("preferable"), m_prefMultSpin->value());
    for (auto it = m_aptSpins.begin(); it != m_aptSpins.end(); ++it)
        config.setAptWeight(it.key(), it.value()->value());

    config.setAgeThreshold(QStringLiteral("outfielder"), m_outfielderAgeSpin->value());
    config.setAgeThreshold(QStringLiteral("goalkeeper"), m_goalkeeperAgeSpin->value());
    config.setSelectionBonus(QStringLiteral("natural_position"), m_naturalPosSpin->value());
    config.setIpSharePercent(m_ipShareSpin->value());
    config.setBridgeTolerance(m_bridgeToleranceSpin->value());
    config.setOffPositionFactor(m_offPositionSpin->value());
    config.setFamiliarityTieTolerance(m_tieToleranceSpin->value());
    {
        SideSwitch::Rules rules;
        for (int line = 0; line < SideSwitch::kLineCount; ++line) {
            rules.leftRight[size_t(line)] = m_sideLeftRightChecks[line]->isChecked();
            rules.centreSide[size_t(line)] = m_sideCentreChecks[line]->isChecked();
        }
        config.setSideSwitchRules(rules);
    }
    {
        PositionFamiliarity::Curve curve;
        curve.full = m_familiarityFullSpin->value();
        curve.lowest = std::min(m_familiarityLowestSpin->value(), curve.full);
        curve.lowestFactor = m_familiarityFactorSpin->value();
        curve.shape = m_familiarityShapeSpin->value();
        config.setFamiliarityCurve(curve);
    }
    config.setSquadManagementSetting(QStringLiteral("max_roles_per_depth_player"),
                                     m_maxDepthRolesSpin->value());
    config.setSquadManagementSetting(QStringLiteral("min_loan_talent_score"),
                                     m_minLoanTalentSpin->value());
    config.setSquadManagementSetting(QStringLiteral("min_loan_age"), m_minLoanAgeSpin->value());
    config.setSquadManagementSetting(QStringLiteral("youth_loan_over_age"),
                                     m_youthLoanOverAgeSpin->value());
    config.setGapAnalysisSetting(QStringLiteral("displacement_threshold"),
                                 m_displacementSpin->value());
    config.setGapAnalysisSetting(QStringLiteral("dropoff_threshold"), m_dropoffSpin->value());
    config.setGapAnalysisSetting(QStringLiteral("wrong_side_penalty"), m_wrongSideSpin->value());
    config.setFreshnessSetting(QStringLiteral("retirement_age"), m_retirementAgeSpin->value());
    config.setFreshnessSetting(QStringLiteral("stale_after_full_uploads"), m_staleUploadsSpin->value());

    auto themeSettings = config.themeSettings();
    themeSettings.insert(QStringLiteral("current_mode"),
                         m_modeCombo->currentData().toString());
    themeSettings.insert(QStringLiteral("theme_preset"),
                         m_pendingPreset.isEmpty() ? QStringLiteral("custom")
                                                   : m_pendingPreset);
    for (auto it = m_pendingColors.constBegin(); it != m_pendingColors.constEnd(); ++it)
        themeSettings.insert(it.key(), it.value());
    themeSettings.insert(QStringLiteral("header_style"),
                         m_headerStyleCombo->currentData().toString());
    themeSettings.insert(QStringLiteral("header_crest_watermark"),
                         m_watermarkCheck->isChecked() ? QStringLiteral("true")
                                                       : QStringLiteral("false"));
    // The selected scheme, plus a copy of its colours so the save keeps them
    // if an own scheme is deleted later.
    const DwrsColorScheme &dwrsScheme = m_dwrsSchemeEditor->scheme();
    themeSettings.insert(QStringLiteral("dwrs_color_scheme"), dwrsScheme.id);
    themeSettings.insert(QStringLiteral("dwrs_color_custom"),
                         QString::fromUtf8(QJsonDocument(dwrsScheme.toJson()).toJson(QJsonDocument::Compact)));
    config.saveThemeSettings(themeSettings);
    setDwrsColorScheme(dwrsScheme);

    // Training profile: stored only when it differs from the standard.
    {
        const TrainingAdvice::TrainingProfile training = m_trainingEditor->profile();
        ProfileStore trainingStore(db);
        const bool standard = training == TrainingAdvice::standardProfile(trainingWindows(m_context));
        clubSettingsOk = clubSettingsOk
                         && (standard ? trainingStore.removeDocument(ProfileStore::trainingProfileDocument())
                                      : trainingStore.writeDocument(ProfileStore::trainingProfileDocument(),
                                                                    QJsonDocument(training.toJson()).toJson(
                                                                        QJsonDocument::Compact),
                                                                    false));
    }

    bool personalitiesChanged = false;
    ProfileStore personalityStore(db);
    if (m_personalityTable->isEnabled() && m_personalityRoots.size() == 2) {
        for (int col = 1; col <= 2; ++col) {
            const QString version = col == 1 ? QStringLiteral("fm24") : QStringLiteral("fm27");
            QJsonObject root = m_personalityRoots.value(version);
            QJsonObject categories = root.value(QStringLiteral("personalities")).toObject();
            // Preserve every old category, including unlisted/custom names.
            if (!root.contains(QStringLiteral("personalities")))
                for (auto it = personalityDefaults().cbegin(); it != personalityDefaults().cend(); ++it)
                    categories.insert(it.key(), it.value());
            bool changed = false;
            for (int row = 0; row < m_personalityTable->rowCount(); ++row) {
                auto *combo = qobject_cast<QComboBox *>(m_personalityTable->cellWidget(row, col));
                if (combo->currentData() == combo->property("originalCategory"))
                    continue;
                changed = true;
                categories.insert(m_personalityTable->item(row, 0)->data(Qt::UserRole).toString(), combo->currentData().toString());
            }
            if (changed) {
                root.insert(QStringLiteral("personalities"), categories);
                clubSettingsOk = clubSettingsOk && personalityStore.saveDefinitions(
                    version, QJsonDocument(root).toJson());
                personalitiesChanged = true;
            }
        }
    }

    QString error = clubSettingsOk ? QString() : db.errorString();
    if (!clubSettingsOk || !transaction.commit(&error)) {
        // Nothing was written; the page shows the stored state again.
        QMessageBox::critical(
            this, tr("Settings"),
            tr("The settings could not be saved. The save keeps its previous state.\n"
               "\n"
               "%1")
                .arg(error.isEmpty() ? config.lastError() : error));
        refresh();
        return;
    }

    const bool analysisChanged = personalitiesChanged || clubChanged || beforeAnalysis != analysisSettings()
                                 || weightsVersion != m_context.fmVersionId();
    if (personalitiesChanged)
        m_context.reloadConfigAndDefinitions();
    if (analysisChanged && !personalitiesChanged) {
        m_context.reloadEngines();
        m_context.applyGraphicsSettings();
    }
    m_theme.reload();
    if (analysisChanged)
        m_context.notifySettingsChanged();

    // Hidden attributes switched off: the values go at once, and the ratings
    // are recalculated without them.
    bool hiddenCleared = false;
    if (clearHidden && db.clearHiddenAttributes()) {
        hiddenCleared = true;
        m_context.reloadFromDatabase();
    }
    if (weightsChanged || hiddenCleared) {
        emit recalcRequested();
    } else {
        QMessageBox::information(this, tr("Settings"), tr("Settings saved."));
    }
}

void SettingsPage::applySideLevel(int level)
{
    const SideSwitch::Rules rules = SideSwitch::preset(SideSwitch::Level(level));
    for (int line = 0; line < SideSwitch::kLineCount; ++line) {
        const QSignalBlocker a(m_sideLeftRightChecks[line]);
        const QSignalBlocker b(m_sideCentreChecks[line]);
        m_sideLeftRightChecks[line]->setChecked(rules.leftRight[size_t(line)]);
        m_sideCentreChecks[line]->setChecked(rules.centreSide[size_t(line)]);
    }
    updateSideLevelFromChecks();
}

void SettingsPage::updateSideLevelFromChecks()
{
    SideSwitch::Rules rules;
    for (int line = 0; line < SideSwitch::kLineCount; ++line) {
        rules.leftRight[size_t(line)] = m_sideLeftRightChecks[line]->isChecked();
        rules.centreSide[size_t(line)] = m_sideCentreChecks[line]->isChecked();
    }
    const int index = m_sideLevelCombo->findData(int(SideSwitch::levelOf(rules)));
    const QSignalBlocker blocker(m_sideLevelCombo);
    m_sideLevelCombo->setCurrentIndex(index);
}

void SettingsPage::updateFamiliarityPreview()
{
    if (!m_familiarityPreview)
        return;
    PositionFamiliarity::Curve curve;
    curve.full = m_familiarityFullSpin->value();
    curve.lowest = std::min(m_familiarityLowestSpin->value(), curve.full);
    curve.lowestFactor = m_familiarityFactorSpin->value();
    curve.shape = m_familiarityShapeSpin->value();
    QStringList parts;
    if (curve.lowest > 1)
        parts << tr("below %1: does not play there").arg(curve.lowest);
    for (int value = curve.lowest; value < curve.full; ++value)
        parts << QStringLiteral("%1: %2").arg(value).arg(QLocale().toString(curve.factor(value), 'f', 2));
    parts << tr("from %1: %2").arg(curve.full).arg(QLocale().toString(1.0, 'f', 2));
    m_familiarityPreview->setText(parts.join(QStringLiteral(" · ")));
}

} // namespace fm
