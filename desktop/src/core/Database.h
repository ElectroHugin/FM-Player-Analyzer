#pragma once

#include "ImportHistory.h"
#include "Player.h"

#include <QHash>
#include <QSet>
#include <QSqlDatabase>
#include <QString>
#include <QStringList>
#include <QVariantList>

#include <functional>
#include <utility>
#include <vector>

class QSqlQuery;

namespace fm {

// One historical DWRS rating row.
struct DwrsEntry {
    int playerId = 0;
    QString role;
    double absolute = 0.0;
    double normalized = 0.0; // 0-100, numeric (legacy stored "68%")
    QString timestamp;       // "yyyy-MM-dd HH:mm:ss[.zzz]"
    QString basisKey, profileId, profileRevision, calculationVersion;
    QDate gameDate;
    QByteArray attributes; // visible-lo-hi-v1: canonical low bytes, then high bytes; 0 means unknown.
};

// Who wrote a batch of ratings: an import (real development) or a
// recalculation of unchanged players (formula, weights or definitions changed).
enum class RatingsOrigin { Import, Recalc };

// Latest rating per (playerId, role).
using LatestRatings = QHash<QPair<int, QString>, QPair<double, double>>; // -> (absolute, normalized)

// The new, typed SQLite schema and all persistence operations.
// Each instance owns one named connection; create one per thread.
class Database
{
public:
    // connectionName must be unique per open database+thread.
    explicit Database(const QString &connectionName);

    // "<prefix>_<n>" with a process-wide counter (thread-safe). Worker threads
    // use this so two overlapping jobs never share — and tear down — a
    // connection name.
    static QString uniqueConnectionName(const QString &prefix);
    ~Database();

    Database(const Database &) = delete;
    Database &operator=(const Database &) = delete;

    // Opens (and creates/migrates if needed) the database file.
    bool open(const QString &filePath);
    void close();
    bool isOpen() const;
    QString errorString() const { return m_error; }
    QString filePath() const { return m_filePath; }

    // --- Transactions ---
    // Nestable: the outermost level is a real transaction, inner levels are
    // SAVEPOINTs. Every write method below manages its own level, so when a
    // caller opens an outer transaction (e.g. a whole HTML import) all of them
    // compose into one atomic unit: a failure anywhere rolls everything back.
    bool beginTransaction();
    bool commitTransaction();
    void rollbackTransaction();

    // Snake_case DB column base name for an attribute ("Off the Ball" -> "off_the_ball").
    static QString attrColumnName(const QString &fullAttrName);

    // --- Players ---
    std::vector<Player> loadPlayers();
    // Just these players (ordered by id; unknown ids are skipped) — the
    // targeted re-read after a save touching a handful of rows.
    std::vector<Player> loadPlayers(const QList<int> &playerIds);

    // What upsertPlayers does with the player_roles junction table.
    enum class RoleWrite {
        Replace, // rewrite each player's roles from Player::assignedRoles
        Keep,    // leave player_roles untouched (caller guarantees roles are unchanged,
                 // e.g. an FM import, which never alters assigned roles)
    };

    // Inserts new players (id == 0) and updates existing ones (id != 0), in
    // one transaction. Assigns fresh ids to inserted players.
    bool upsertPlayers(std::vector<Player> &players, RoleWrite roles = RoleWrite::Replace);

    // Rewrites only the assigned roles of the given players (id -> roles), in one
    // transaction — far cheaper than a full upsert when nothing else changed.
    bool replacePlayerRoles(const std::vector<std::pair<int, QStringList>> &rolesById);

    bool deletePlayers(const QList<int> &playerIds);

    // Gives an existing player a new uid (ID unification: the DB row keeps
    // its id, history and app-managed columns).
    bool renamePlayerUid(int playerId, const QString &newUid);

    // Merges a corrupted duplicate into the real record: moves the DWRS
    // history (skipping rows that would collide) and deletes the bad player.
    // App-managed field merging happens at the Player level in the importer.
    bool mergePlayerInto(int badPlayerId, int goodPlayerId);

    // --- DWRS history ---
    // A Recalc batch also records its timestamps in dwrs_recalcs.
    // progress(rowsWritten, totalRows) follows the write of a large batch.
    bool appendDwrsRatings(const std::vector<DwrsEntry> &entries,
                           RatingsOrigin origin = RatingsOrigin::Import, bool recordHistory = true,
                           const std::function<void(int, int)> &progress = {});
    LatestRatings latestDwrsRatings();
    // Streams every dwrs_latest row in (player_id, role) order — the table's
    // primary-key order, so SQLite scans without a separate sort. Used to
    // build both rating caches in one pass (RatingsUpdater::loadRatingCaches).
    // Returns false with errorString() set when the query fails, so a failed
    // read cannot pass for an empty ratings table.
    bool forEachLatestDwrsRating(
        const std::function<void(int playerId, const QString &role, double absolute,
                                 double normalized)> &visit);
    // Latest ratings of just these players (queried in id chunks).
    LatestRatings latestDwrsRatings(const QList<int> &playerIds);
    // Full history for a set of players (optionally one role), ordered by
    // player, role, timestamp.
    std::vector<DwrsEntry> dwrsHistory(const QList<int> &playerIds,
                                       const QString &role = QString());
    // History timestamps written by recalculations (see RatingsOrigin).
    QSet<QString> dwrsRecalcTimestamps();

    // --- Import log and player snapshots (see ImportHistory) ---
    // Appends one import; returns its id (0 on error).
    int addImport(const ImportHistory::ImportRecord &record);
    // All imports, oldest first.
    std::vector<ImportHistory::ImportRecord> imports();
    // In-game date of the newest import that had one (invalid: none).
    QDate lastGameDate();
    // Each player's newest snapshot dated before `before` (all players).
    QHash<int, ImportHistory::Snapshot> latestSnapshotsBefore(const QDate &before);
    // Inserts or replaces snapshots by (player, period).
    bool upsertSnapshots(const std::vector<ImportHistory::Snapshot> &snapshots);
    // Removes the monthly snapshots of these players in the month of `date`.
    bool deleteMonthSnapshots(const QList<int> &playerIds, const QDate &date);
    // In-game date of each player's monthly snapshot for date's month.
    QHash<int, QDate> monthSnapshotDates(const QDate &date);
    // Remembers that an import of this in-game date contained these players.
    bool markMonthSeen(const QList<int> &playerIds, const QDate &date);
    // Forgets those marks for months before this date (condensed seasons).
    bool pruneMonthSeenBefore(const QDate &before);
    // Monthly snapshots dated before `before` (condensing candidates).
    std::vector<ImportHistory::Snapshot> monthlySnapshotsBefore(const QDate &before);
    // Deletes snapshots by (player, period key).
    bool deleteSnapshots(const std::vector<std::pair<int, QString>> &keys);
    // A player's snapshots, oldest first.
    std::vector<ImportHistory::Snapshot> snapshots(int playerId);

    // --- Settings (key/value; same keys as legacy) ---
    QString setting(const QString &key, const QString &defaultValue = QString());
    bool setSetting(const QString &key, const QString &value);
    bool removeSetting(const QString &key);
    // Forgets every player's hidden attributes (the user switched reading
    // them off).
    bool clearHiddenAttributes();

    // --- National squad / shortlist (sets of player ids) ---
    QList<int> nationalSquadIds();
    bool setNationalSquadIds(const QList<int> &ids);
    QList<int> shortlistIds();
    bool setShortlistIds(const QList<int> &ids);

    // --- Training roles (player id -> chosen training-advice role) ---
    QHash<int, QString> trainingRoles();
    // Empty role removes the row (revert to auto-pick).
    bool setTrainingRole(int playerId, const QString &role);

    // --- Long-term injuries (set of player ids, hand-maintained) ---
    bool setLongTermInjured(int playerId, bool injured);

    // --- Squad registration (player id -> hand-maintained status) ---
    // Writes all given players in one transaction; a default status removes
    // the row.
    bool setRegistrations(const std::vector<std::pair<int, PlayerRegistration>> &byId);

    // --- Maintenance ---
    // Copies the db file to <backupsDir>/<name>_backup_<ts>.db and keeps the
    // newest 3 backups of exactly this save (other saves' backups and the one
    // just written are never rotated away). True only if the new backup exists.
    static bool createBackup(const QString &dbFilePath, const QString &backupsDir,
                             QString *errorOut = nullptr);
    // Consistent copy of an SQLite file (VACUUM INTO), including committed
    // changes still in its -wal sidecar. Opens the source read-only; the
    // target must not exist and is removed again on failure.
    static bool snapshotTo(const QString &sourcePath, const QString &targetPath,
                           QString *errorOut = nullptr);

    QSqlDatabase &handle() { return m_db; }

private:
    bool initSchema();
    bool createInitialSchema();          // fresh DB -> current shape
    bool migrateV1ToV2();                 // add dwrs_latest, drop dead columns
    bool migrateV2ToV3();                 // add last_seen_update (freshness tracking)
    bool migrateV3ToV4();                 // add training_roles table
    bool migrateV4ToV5();                 // add player_registration table
    bool migrateV5ToV6();                 // re-base freshness stamps on full exports
    bool migrateV6ToV7();                 // expire stale manual U21 decisions
    bool migrateV7ToV8();                 // long-term injuries table
    bool migrateV8ToV9();                 // dwrs_recalcs table
    bool migrateV9ToV10();                // communication/eccentricity columns
    bool migrateV10ToV11();               // import log + player snapshots
    bool migrateV11ToV12();               // non-EU + not-registrable flags
    bool migrateToV14();                  // player_registration_extra (2.2.3 fields)
    bool migrateToV15();                  // registration stash + snapshot_seen
    bool migrateToV17();                  // remaining visible attribute ranges
    bool migrateToV18();                  // rating provenance (dwrs_provenance, basis_key)
    bool migrateToV19();                  // rating inputs once per player and batch
    bool migrateToV20();                  // position familiarity, opt-in hidden attributes
    void compactIfMostlyFree();           // VACUUM when over half the file is free pages
    bool m_vacuumAfterMigration = false;
    bool migrateToV16();                  // imported natural positions + manual override
    static QStringList createV15Sql();
    // Hands parked 2.2.3 registration fields to the surviving duplicate.
    bool reconcileRegistrationStash();
    bool clearStash(const QList<int> &playerIds);
    static QStringList createImportHistorySql(); // shared by create + migrate paths
    static QString createDwrsLatestSql(); // shared by create + migrate paths
    static QString createPlayerRegistrationSql();
    static QString createPlayerRegistrationExtraSql(); // ditto
    static QString createLongTermInjuriesSql();   // ditto
    static QString createDwrsRecalcsSql();        // ditto
    std::vector<Player> loadPlayersImpl(const QList<int> *ids); // nullptr = all
    bool exec(const QString &sql);
    // Runs `sqlTemplate` (with one "%1" for a "?,?,…" id placeholder list) for
    // the ids in chunks, keeping every statement below SQLite's bound-variable
    // limit; onRow is called for each result row.
    bool forEachIdChunk(const QList<int> &ids, const QString &sqlTemplate,
                        const QVariantList &trailingBinds,
                        const std::function<void(const QSqlQuery &)> &onRow);

    QSqlDatabase m_db;
    QString m_connectionName;
    QString m_filePath;
    QString m_error;
    int m_transactionDepth = 0; // 0 = none, 1 = outer, >1 = savepoints

    // In-memory cache of the settings table (queried several times per page
    // refresh). m_settingsLoaded marks keys whose DB state is known; a loaded
    // key absent from m_settingsCache means "no row" (returns the caller's
    // default). Kept coherent through setSetting()/removeSetting(). Per-instance
    // and therefore per-connection/thread, so no locking is needed.
    QHash<QString, QString> m_settingsCache;
    QSet<QString> m_settingsLoaded;
};

// RAII outer transaction: rolls back on scope exit unless commit() succeeded.
class ScopedTransaction
{
public:
    explicit ScopedTransaction(Database &db)
        : m_db(db)
        , m_active(db.beginTransaction())
    {
    }
    ~ScopedTransaction()
    {
        if (m_active)
            m_db.rollbackTransaction();
    }
    ScopedTransaction(const ScopedTransaction &) = delete;
    ScopedTransaction &operator=(const ScopedTransaction &) = delete;

    bool isActive() const { return m_active; }
    bool commit()
    {
        if (!m_active)
            return false;
        m_active = false;
        return m_db.commitTransaction();
    }

private:
    Database &m_db;
    bool m_active;
};

} // namespace fm
