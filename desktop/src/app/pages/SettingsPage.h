#pragma once

#include "core/ColorTemplates.h"
#include "core/DwrsDisplay.h"

#include <memory>

#include "PageBase.h"

#include <QHash>
#include <QJsonObject>

class QCheckBox;
class QDateEdit;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;
class QSpinBox;
class QStackedWidget;
class QTableWidget;

namespace fm {

class TrainingProfileEditor;
class UpdateChecker;

class ThemeManager;
class RatingProfileEditor;
class DwrsColorSchemeEditor;

// Central settings page. A section list on the left (grouped: save, data,
// calculation, program) switches between short pages of cards; one footer
// saves everything. Explanations are folded away behind a small toggle.
class SettingsPage : public PageBase
{
    Q_OBJECT

public:
    SettingsPage(AppContext &context, ThemeManager &theme, QWidget *parent = nullptr);

    void refresh() override;
    bool confirmLeave() override;

    // Opens a section by its id, e.g. "dwrs_weights" (screenshot tour); false if unknown.
    bool openSettingsSection(const QString &sectionId);
    // "settings_squad_analysis" (from a hint on another page) opens that section.
    void showSection(const QString &pageId) override;

signals:
    void recalcRequested(); // weights changed or asked for -> MainWindow runs the recalc

private:
    QWidget *buildClubPage();
    QWidget *buildNationalPage();
    QWidget *buildRegistrationPage();
    QWidget *buildImportPage();
    QWidget *buildHistoryPage();
    QWidget *buildGraphicsPage();
    QWidget *buildWeightsPage();
    RatingProfileEditor *m_ratingProfileEditor = nullptr;
    QLabel *m_activeRatingLabel = nullptr;
    void updateActiveRatingProfile();
    QWidget *buildSquadPage();
    QWidget *buildTrainingPage();
    QWidget *buildPersonalityPage();
    void refreshPersonalities();
    QTableWidget *m_personalityTable = nullptr;
    QHash<QString, QJsonObject> m_personalityRoots;
    QWidget *buildThemePage();
    QWidget *buildDatabasePage();
    void addSection(const QString &groupTitle, const QString &title, const char *sectionId,
                    QWidget *page);

    QListWidget *m_nav = nullptr;
    QStackedWidget *m_stack = nullptr;
    QHash<QString, int> m_sectionRows; // section id -> nav row
    QString m_currentNavGroup;
    QLabel *m_footerScope = nullptr;
    void saveAll();
    void updateContrastWarning();

    ThemeManager &m_theme;

    // Weights tab widgets keyed by category / option name.
    QHash<QString, QDoubleSpinBox *> m_weightSpins;
    QHash<QString, QDoubleSpinBox *> m_gkWeightSpins;
    QDoubleSpinBox *m_keyMultSpin = nullptr;
    QDoubleSpinBox *m_prefMultSpin = nullptr;
    QHash<QString, QDoubleSpinBox *> m_aptSpins;

    // Thresholds tab.
    QSpinBox *m_outfielderAgeSpin = nullptr;
    QSpinBox *m_goalkeeperAgeSpin = nullptr;
    QDoubleSpinBox *m_naturalPosSpin = nullptr;
    QSpinBox *m_ipShareSpin = nullptr; // FM26+: share of the in-possession role
    QDoubleSpinBox *m_bridgeToleranceSpin = nullptr;
    QDoubleSpinBox *m_offPositionSpin = nullptr;
    QSpinBox *m_familiarityFullSpin = nullptr;
    QSpinBox *m_familiarityLowestSpin = nullptr;
    QDoubleSpinBox *m_familiarityFactorSpin = nullptr;
    QDoubleSpinBox *m_familiarityShapeSpin = nullptr;
    QLabel *m_familiarityPreview = nullptr;
    // Automatic line-up (FM27): side switches and the specialist allowance.
    QComboBox *m_sideLevelCombo = nullptr;
    QList<QCheckBox *> m_sideLeftRightChecks; // per SideSwitch::Line
    QList<QCheckBox *> m_sideCentreChecks;
    QDoubleSpinBox *m_tieToleranceSpin = nullptr;
    void applySideLevel(int level);   // combo -> checkboxes
    void updateSideLevelFromChecks(); // checkboxes -> combo
    void updateFamiliarityPreview();
    QSpinBox *m_maxDepthRolesSpin = nullptr;
    QSpinBox *m_minLoanTalentSpin = nullptr;
    QSpinBox *m_minLoanAgeSpin = nullptr;
    QSpinBox *m_youthLoanOverAgeSpin = nullptr;
    QDoubleSpinBox *m_displacementSpin = nullptr;
    QDoubleSpinBox *m_dropoffSpin = nullptr;
    QDoubleSpinBox *m_wrongSideSpin = nullptr;
    QSpinBox *m_retirementAgeSpin = nullptr;   // Freshness X
    QSpinBox *m_staleUploadsSpin = nullptr;    // Freshness Y
    // Training age windows (peak/locked per group).
    TrainingProfileEditor *m_trainingEditor = nullptr;

    // Theme tab: preset picker + color buttons per mode+role.
    QComboBox *m_modeCombo = nullptr;
    QComboBox *m_presetCombo = nullptr;
    QPushButton *m_deleteTemplateButton = nullptr;
    QComboBox *m_headerStyleCombo = nullptr;
    QCheckBox *m_watermarkCheck = nullptr;
    std::unique_ptr<ColorTemplateStore> m_templates;
    QHash<QString, QPushButton *> m_colorButtons; // "night_primary_color" etc.
    QHash<QString, QString> m_pendingColors;
    QString m_pendingPreset;
    QLabel *m_contrastLabel = nullptr;
    // DWRS colours: scheme picker, own schemes (app-wide) and the editor.
    QComboBox *m_dwrsSchemeCombo = nullptr;
    QPushButton *m_dwrsDeleteSchemeButton = nullptr;
    DwrsColorSchemeEditor *m_dwrsSchemeEditor = nullptr;
    QList<DwrsColorScheme> m_dwrsCustomSchemes;
    QWidget *buildDwrsColorPage();
    void fillDwrsSchemeCombo(const QString &selectId);

    void applyPresetToPending(const QString &presetId);
    // Built-in presets and the user's templates, grouped by league; own
    // templates without a league under "Custom".
    void fillPresetCombo();
    void saveColorTemplate();
    void deleteColorTemplate();
    void selectPresetInCombo(const QString &presetId);
    void markCustomPreset();

    // Database tab.
    QCheckBox *m_autoOpenCheck = nullptr;
    // Updates (app-wide, apply immediately).
    QCheckBox *m_updateCheckBox = nullptr;
    QCheckBox *m_updateTestBuildsBox = nullptr;
    QCheckBox *m_whatsNewBox = nullptr;
    QPushButton *m_updateNowButton = nullptr;
    QLabel *m_updateStatus = nullptr;
    UpdateChecker *m_updateChecker = nullptr; // created on the first "Check now"
    void checkForUpdatesNow();
    void showLastUpdateCheck();
    QCheckBox *m_attributeMaskingCheck = nullptr; // per save: FM27 save-game import
    QCheckBox *m_hiddenAttributesCheck = nullptr; // per save: opt-in, off by default
    QCheckBox *m_historyAllCheck = nullptr; // per save: snapshots of every player
    QDateEdit *m_seasonStartEdit = nullptr; // per save: first day of a season (day + month)
    QCheckBox *m_liveSaveCheck = nullptr;          // per save: follow an FM27 save
    QLineEdit *m_liveSaveEdit = nullptr;
    QComboBox *m_dbCombo = nullptr;

    // Club tab (settings table keys, same as legacy).
    QComboBox *m_fmVersionCombo = nullptr;
    QLabel *m_weightsVersionLabel = nullptr;
    QLineEdit *m_importDirEdit = nullptr; // app-wide (config.ini), not per save
    QComboBox *m_gameLanguageCombo = nullptr; // per save: language of HTML/CSV exports
    QComboBox *m_userClubCombo = nullptr;
    QComboBox *m_secondClubCombo = nullptr;
    QLineEdit *m_clubCountryEdit = nullptr;
    QLineEdit *m_fullClubNameEdit = nullptr;
    QLineEdit *m_stadiumEdit = nullptr;
    QLabel *m_logoPreview = nullptr;
    QPushButton *m_logoRemoveButton = nullptr;
    void chooseLogo();
    void removeLogo();
    void updateLogoPreview();
    // Optional portraits/crests from the FM graphics folder.
    QCheckBox *m_graphicsCheck = nullptr;
    QWidget *m_graphicsBody = nullptr;
    QLineEdit *m_graphicsDirEdit = nullptr;
    QLineEdit *m_clubFmIdEdit = nullptr;
    QLabel *m_graphicsStatus = nullptr;
    QLabel *m_graphicsCrestPreview = nullptr;
    void updateGraphicsStatus();
    QComboBox *m_favTactic1Combo = nullptr;
    QComboBox *m_favTactic2Combo = nullptr;
    QWidget *m_registrationCard = nullptr;
    QLabel *m_registrationUnavailable = nullptr;
    QComboBox *m_registrationLeagueCombo = nullptr;
    QCheckBox *m_registrationUefaCheck = nullptr;
    QSpinBox *m_registrationMinGkSpin = nullptr;
    QLineEdit *m_natNameEdit = nullptr;
    QLabel *m_flagPreview = nullptr;
    QPushButton *m_flagRemoveButton = nullptr;
    void chooseFlag();
    void removeFlag();
    void updateFlagPreview();
    QLineEdit *m_natCodeEdit = nullptr;
    QSpinBox *m_natAgeSpin = nullptr;
    QComboBox *m_natFav1Combo = nullptr;
    QComboBox *m_natFav2Combo = nullptr;
};

} // namespace fm
