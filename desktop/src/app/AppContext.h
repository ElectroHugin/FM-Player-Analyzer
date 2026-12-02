#pragma once
#include "core/DwrsColorScheme.h"

#include "AppPaths.h"
#include "GraphicsLibrary.h"
#include "core/AppConfig.h"
#include "core/Constants.h"
#include "core/Database.h"
#include "core/Definitions.h"
#include "core/DwrsEngine.h"
#include "core/PlayerStatus.h"
#include "core/PlayerStore.h"
#include "core/RatingProfileLibrary.h"
#include "core/RatingSnapshot.h"
#include "core/RatingSelectionStore.h"
#include "core/Registration.h"
#include "core/ScoutSearch.h"
#include "core/SquadBuilder.h"
#include "core/TacticExplorer.h"

#include <QFuture>
#include <QList>
#include <QObject>

#include <memory>

namespace fm {

// Owns all application state: paths, config, definitions, the open database,
// the in-memory player store, the analysis engines and the ratings caches.
// Pages read from here and connect to dataChanged().
class AppContext : public QObject
{
    Q_OBJECT

public:
    explicit AppContext(QObject *parent = nullptr);
    ~AppContext() override;

    // Call after the data dir is settled (first-run dialog done). Loads
    // config/definitions and, unless openActiveDatabase is false, opens the
    // active database. Without it, nothing database-backed may be used until
    // openDatabase() succeeded (the start screen picks the save first).
    bool initialize(QString *errorOut = nullptr, bool openActiveDatabase = true);

    // True once a database is open.
    bool hasDatabase() const { return m_database != nullptr; }

    AppPaths &paths() { return m_paths; }
    AppConfig &config() { return *m_config; }
    Definitions &definitions() { return *m_definitions; }
    Database &database() { return *m_database; }
    PlayerStore &store() { return m_store; }
    // Bumped whenever the store is replaced as a whole (reload, import result,
    // save switch): Player* taken before then dangle. In-place row updates
    // (refreshPlayers) keep it, their pointers stay valid.
    quint64 storeGeneration() const { return m_storeGeneration; }
    DwrsEngine &dwrsEngine() { return *m_dwrsEngine; }
    SquadBuilder &squadBuilder() { return *m_squadBuilder; }
    TacticExplorer &tacticExplorer() { return *m_tacticExplorer; }

    // --- Rating profile library and active snapshot ---
    // The library is shared across all saves; the active profile is per-save.
    // The snapshot is immutable once published; workers receive a copy of the
    // shared_ptr and are unaffected by subsequent profile changes.
    const RatingProfileLibrary &ratingLibrary() const { return m_ratingLibrary; }
    // Returns the compiled snapshot for the active save's rating profile,
    // or nullptr when no profile is active or compilation failed.
    std::shared_ptr<const RatingSnapshot> ratingSnapshot() const { return m_ratingSnapshot; }
    // Profile ID stored in the open save's profile settings ("" = none / legacy).
    QString activeRatingProfileId() const;
    // Activates the named profile for the open save: persists the choice,
    // recompiles the snapshot and emits ratingProfileChanged(). Returns an
    // error string on failure, empty on success.
    QString activateRatingProfile(const QString &profileId);
    // Profile name of the open save's selection ("" without a save).
    QString activeRatingProfileName() const;
    // An existing FM27 save has not yet chosen between its previous ratings
    // and the new FM27 profile (asked once).
    bool ratingDecisionPending() const;
    // True once after opening a save whose built-in rating profile was
    // replaced by newer built-in data; its ratings need a recalculation.
    bool takeBuiltinRatingUpdate();
    // Records "keep the previous profile" for that one-time question.
    QString keepPreviousRatingProfile();
    // Profile switches of the open save, oldest first: (in-game date or, if
    // unknown, the local date of the switch; profile name).
    QList<QPair<QString, QString>> ratingProfileSwitches() const;
    // Re-reads the shared library file (after the editor saved it).
    // The DWRS colour scheme a save selects (Settings -> DWRS colours):
    // a built-in, an own scheme or its unsaved custom colours. Falls back to
    // "Original".
    DwrsColorScheme resolveDwrsColorScheme(const QHash<QString, QString> &themeSettings) const;
    void reloadRatingLibrary();
    // Profiles of the library usable with the open save's game.
    QList<RatingProfile> compatibleRatingProfiles() const;

    // uid-keyed latest normalized ratings (master_role_ratings equivalent),
    // limited to each player's currently assigned roles.
    const RoleRatings &ratings() const { return m_ratings; }
    // id-keyed latest (absolute, normalized) — raw, may still contain roles the
    // player no longer has; look it up via assignedRoles.
    const LatestRatings &latestRatings() const { return m_latestRatings; }

    QString currentDbName() const;
    QStringList availableDatabases() const;

    // Switches/creates the active database and reloads everything.
    bool openDatabase(const QString &dbName, QString *errorOut = nullptr);

    // Creates a new, empty save for the given FM version and opens it. Fails
    // if a save with that name already exists. The new save's profile starts
    // from the defaults, or as a copy of the profile of save copyProfileFrom
    // (weights, colors, options, roles/tactics, logo; not club or players).
    bool createDatabase(const QString &dbName, const QString &fmVersionId,
                        QString *errorOut = nullptr);
    bool createDatabase(const QString &dbName, const QString &fmVersionId,
                        const QString &copyProfileFrom, QString *errorOut);

    // --- Profile of the open save (see desktop/PROFILE.md) ---
    // Weights, options and colors: config() (attached to the open save).
    // Roles/tactics: definitions(); edits are stored with saveDefinitions().
    // Club/national settings, favorites, bridges: database().setting().
    // Logo and flag: profileImage()/setProfileImage() (PNG bytes; empty = none).
    enum class ProfileImage { ClubLogo, NationalFlag };
    QByteArray profileImage(ProfileImage image);
    bool setProfileImage(ProfileImage image, const QByteArray &png, QString *errorOut = nullptr);
    // --- Optional pictures from the FM graphics folder (off by default) ---
    // graphics() is idle unless the open save enabled it (config().graphicsEnabled()).
    GraphicsLibrary &graphics() { return *m_graphics; }
    // Re-applies the save's graphics settings (after open/settings save).
    void applyGraphicsSettings(bool forceRescan = false);
    // FM club id for a club name: the own club's id (setting "club_fm_id")
    // or one remembered in "club_fm_ids" (JSON {name: id}). 0 = unknown.
    quint32 clubFmId(const QString &clubName);
    bool setClubFmId(const QString &clubName, quint32 id);
    // Crest for any club, scaled to size: for the own club the logo stored in
    // the profile wins (a deliberate choice), then the graphics folder by club
    // id. Null pixmap = none (pages then show nothing, as before).
    QPixmap clubCrest(const QString &clubName, int size);

    // The image the club header shows (club crest, or the flag in national
    // mode). Club mode: the PNG stored in the profile, otherwise (graphics
    // folder on) the own club's crest by club id. Empty = none.
    QByteArray headerCrest();
    // The own club's crest as PNG/image bytes: the profile logo, else the
    // graphics folder, else the copy kept in the save (see
    // refreshCachedCrest). Empty = none (initials are shown).
    QByteArray ownClubCrestData();
    // Keeps the save's copy of the graphics-folder crest current: renews it
    // when the folder has a (different) crest for the own club, drops it when
    // the own club changed. Runs after a save opens, after imports and when
    // the graphics index is ready.
    void refreshCachedCrest();
    // Writes the edited definitions (definitions().setRoot()) into the open
    // save's profile and reloads them with the engines.
    bool saveDefinitions(QString *errorOut = nullptr);

    // Re-reads players + ratings from the database into memory.
    void reloadFromDatabase();

    // Re-reads only the DWRS ratings (players untouched). Cheaper than a full
    // reload after a recalc, and keeps existing Player* references valid.
    void reloadRatings();

    // Targeted refresh after a save that touched a handful of players: re-reads
    // just those rows and patches them into the store IN PLACE (rows and Player*
    // stay valid) plus their rating-cache entries — instead of reloading ~35k
    // players and ~500k ratings on the UI thread. Falls back to a full reload
    // when an id is unknown to the store or gone from the database.
    void refreshPlayers(const QList<int> &playerIds);

    // Same for ratings only (after a partial DWRS recalc of these players).
    void refreshRatings(const QList<int> &playerIds);

    // Replaces the national squad in the database and refreshes exactly the
    // players whose membership can have changed (old + new members).
    // false (DB error, errorString via database()) leaves everything unchanged.
    bool setNationalSquad(const QList<int> &playerIds);

    // Swaps in a complete state that already mirrors the database — the import
    // pipeline builds it on its worker thread (store in loadPlayers() order plus
    // both rating caches) — so the UI thread does no loading at all.
    void adoptState(PlayerStore store, LatestRatings latestRatings, RoleRatings ratings);

    // Re-reads config-dependent engine state (after settings changes).
    void reloadEngines();

    // Lets the settings page announce changed DB settings (club identity,
    // favorites, …) so header and pages refresh without a full reload.
    void notifySettingsChanged() { emit dataChanged(); }
    // Grows with every dataChanged()/databaseChanged(): a page may keep an
    // expensive result while this stays the same.
    quint64 dataGeneration() const { return m_dataGeneration; }

    // Re-reads config.ini and the open save's profile (settings, roles and
    // tactics) and refreshes the engines. Returns false if the definitions
    // failed to reload; the previously loaded definitions are kept intact in
    // that case (errorString via definitions()).
    bool reloadConfigAndDefinitions();

    // Player the profile page should show on next activation (sidebar search,
    // "open profile" actions). Consumed by the Player Profile page (M9).
    QString pendingProfileUid() const { return m_pendingProfileUid; }
    void setPendingProfileUid(const QString &uid) { m_pendingProfileUid = uid; }

    // Same one-shot handoff for the edit page and the comparison page
    // (player context menus).
    QString takePendingEditUid()
    {
        const QString uid = m_pendingEditUid;
        m_pendingEditUid.clear();
        return uid;
    }
    void setPendingEditUid(const QString &uid) { m_pendingEditUid = uid; }
    QStringList takePendingComparisonUids()
    {
        const QStringList uids = m_pendingComparisonUids;
        m_pendingComparisonUids.clear();
        return uids;
    }
    // Role the comparison page should open with (transfer-target cards).
    void setPendingComparisonRole(const QString &role) { m_pendingComparisonRole = role; }
    QString takePendingComparisonRole()
    {
        const QString role = m_pendingComparisonRole;
        m_pendingComparisonRole.clear();
        return role;
    }
    void addPendingComparisonUid(const QString &uid)
    {
        if (!m_pendingComparisonUids.contains(uid))
            m_pendingComparisonUids.append(uid);
    }
    // Scouting search handed over from the Best XI (bridge search by
    // right-click); the scouting page takes it on its next refresh.
    void setPendingScoutSearch(const ScoutSearchRequest &request)
    {
        m_pendingScoutSearch = request;
        m_hasPendingScoutSearch = true;
    }
    bool takePendingScoutSearch(ScoutSearchRequest *request)
    {
        if (!m_hasPendingScoutSearch)
            return false;
        *request = m_pendingScoutSearch;
        m_pendingScoutSearch = ScoutSearchRequest();
        m_hasPendingScoutSearch = false;
        return true;
    }

    // Background work (HTML import, DWRS recalcs) reads the engines and
    // definitions owned here from a worker thread. Every such job registers its
    // future, so nothing that invalidates that state — an engine/definitions
    // reload, a database switch, shutdown — can run underneath a live worker.
    void registerBackgroundTask(const QFuture<void> &future);
    bool hasRunningBackgroundTask() const;
    // Blocks until every registered job has finished (no-op when idle).
    void waitForBackgroundTasks();

    // Pages/menus ask the main window to switch pages through this.
    void requestNavigation(const QString &pageId) { emit navigationRequested(pageId); }

    // Sidebar management mode (club vs. national). Session state like the
    // legacy 'management_mode'; pages shared between both modes scope their
    // player pool with this.
    bool nationalUiMode() const { return m_nationalUiMode; }
    void setNationalUiMode(bool national) { m_nationalUiMode = national; }

    // National team settings (same DB keys as legacy).
    QString nationalTeamName() { return m_database->setting(QStringLiteral("national_team_name")); }
    QString nationalTeamCode()
    {
        return m_database->setting(QStringLiteral("national_team_country_code"));
    }
    int nationalTeamAgeLimit()
    {
        const QString value =
            m_database->setting(QStringLiteral("national_team_age_limit"));
        return value.isEmpty() ? 0 : value.toInt();
    }

    // Per-database upload counter (incremented once per full HTML import).
    // Drives data-freshness together with each player's lastSeenUpdate.
    int updateCounter()
    {
        return m_database->setting(QStringLiteral("update_counter"), QStringLiteral("0")).toInt();
    }

    // Convenience settings accessors (stored in the DB settings table).
    QString userClub() { return m_database->setting(QStringLiteral("user_club")); }
    QString secondTeamClub() { return m_database->setting(QStringLiteral("second_team_club")); }
    // FM release of this database: selects export layout, roles/tactics and
    // attribute weights. Chosen when the save is created.
    QString fmVersionId()
    {
        return m_database->setting(QStringLiteral("fm_version"), defaultFmVersionId());
    }
    // Switches the active database to another FM version and loads its
    // profile. Only allowed while the database holds no players; false (with
    // a message) otherwise or on failure.
    bool setFmVersion(const QString &versionId, QString *errorOut = nullptr);

    // Start folder for the FM export file dialogs.
    QString htmlExportDir() { return m_config->effectiveHtmlExportDir(fmVersionId()); }
    // The save's game-language setting for reading exports (see GameLanguage).
    QString gameLanguage() const { return m_config->gameLanguage(); }
    bool nationalModeEnabled()
    {
        return m_database->setting(QStringLiteral("national_mode_enabled")) == QLatin1String("true");
    }

    // Squad-registration rules chosen for this database, limited to what the
    // active FM version models (an unsupported choice reads as None).
    Registration::Settings registrationSettings();

    // Persists one player's registration status (normalized) and patches the
    // store in place. false (DB error, errorString via database()) changes
    // nothing.
    bool setPlayerRegistration(const QString &uid, PlayerRegistration registration);

    // Marks a player as out long-term (or fit again) and patches the store in
    // place. false (DB error, errorString via database()) changes nothing.
    bool setLongTermInjured(const QString &uid, bool injured);

    // Current freshness thresholds + upload counter + user club, for
    // PlayerStatus::isRetired. Build once per pool, not per player.
    PlayerStatus::FreshnessContext freshnessContext();
    // National code, age limit and freshness, for PlayerStatus::isAvailableForNation.
    PlayerStatus::NationalCriteria nationalCriteria();

signals:
    // Player data or ratings changed — pages must refresh.
    void dataChanged();
    // The open save's profile was (re)loaded: colors, day/night mode, logo,
    // weights. Emitted before the players of a newly opened save load.
    void profileChanged();
    // The active rating profile or its compiled snapshot changed.
    // Consumers that cache rating results must invalidate their caches.
    void ratingProfileChanged();
    // A different profile was activated for the open save: every stored rating
    // must be recalculated (as a recalculation, not as player development).
    void ratingRecalcRequested();
    // A different database file was opened. Its players are already loaded;
    // no separate dataChanged() precedes it, so listeners treat this as the
    // store having been replaced as well.
    void databaseChanged(const QString &dbName);
    // Switch to the given page (handled by MainWindow).
    void navigationRequested(const QString &pageId);

private:
    // Loads the roles/tactics of db's profile for this version (seeding them
    // on first use, applying newer shipped data) and rebuilds the engines.
    bool activateFmVersion(Database &db, const QString &versionId, QString *errorOut);
    bool openDatabaseImpl(const QString &dbName, const QString &copyProfileFrom,
                          QString *errorOut);
    bool copyProfile(Database &target, const QString &sourceName, QString *errorOut);
    void migrateProfileImages(Database &db);

    // Rebuilds m_latestRatings/m_ratings from dwrs_latest against the store.
    void rebuildRatingsCache();
    // Players + both rating caches from the open database, without signals.
    void loadFromDatabase();

    AppPaths m_paths;
    std::unique_ptr<AppConfig> m_config;
    std::unique_ptr<Definitions> m_definitions;
    std::unique_ptr<Database> m_database;
    PlayerStore m_store;
    std::unique_ptr<DwrsEngine> m_dwrsEngine;
    std::unique_ptr<SquadBuilder> m_squadBuilder;
    std::unique_ptr<TacticExplorer> m_tacticExplorer;
    std::unique_ptr<GraphicsLibrary> m_graphics;
    RoleRatings m_ratings;
    quint64 m_dataGeneration = 0;
    quint64 m_storeGeneration = 0;
    LatestRatings m_latestRatings;
    QString m_pendingProfileUid;
    QString m_pendingEditUid;
    QStringList m_pendingComparisonUids;
    QString m_pendingComparisonRole;
    ScoutSearchRequest m_pendingScoutSearch;
    bool m_hasPendingScoutSearch = false;
    bool m_nationalUiMode = false;
    QList<QFuture<void>> m_backgroundTasks;
    // Rating profile library (shared, app-wide) and active compiled snapshot.
    RatingProfileLibrary m_ratingLibrary;
    std::shared_ptr<const RatingSnapshot> m_ratingSnapshot;
    // Loads/refreshes the library from disk and rebuilds the active snapshot.
    void recompileRatingSnapshot();
    // Loads or creates the open save's rating selection (after its definitions).
    void initializeRatingSelection(Database &db);
    std::optional<RatingSelection> m_ratingSelection;
    bool m_builtinRatingUpdated = false;
};

} // namespace fm
