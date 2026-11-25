<?php

/** @generate-class-entries */
/** @generate-function-entries */
/** @tentative-return-type */
/** @generate-legacy-arginfo 80400 */

namespace FireBird;
/**
 * fetch to return blob fields as strings
 * @var int
 * @cvalue FBP_FETCH_BLOB_TEXT
 */
const FETCH_BLOB_TEXT = UNKNOWN;

/**
 * fetch DATE, TIME and TIMESTAMP as int ticks, Firebird's native resolution:
 * 1/10000 s since 0001-01-01 00:00 (TIME: since midnight).
 * WITH TIME ZONE types give UTC ticks, the zone is dropped.
 * Binding an int to a date/time parameter takes the same ticks (UTC for WITH TIME ZONE, stored with zone +00:00).
 * @var int
 * @cvalue FBP_FETCH_DATETIME_TICKS
 */
const FETCH_DATETIME_TICKS = UNKNOWN;

/**
 * @see FETCH_DATETIME_TICKS
 * @var int
 * @cvalue FBP_TICKS_PER_SECOND
 */
const TICKS_PER_SECOND = UNKNOWN;

/**
 * @see FETCH_DATETIME_TICKS
 * @var int
 * @cvalue FBP_TICKS_PER_DAY
 */
const TICKS_PER_DAY = UNKNOWN;

/**
 * Option to check if Used Blob->type is segmented.
 * @see Blob::$type
 * @var int
 * @cvalue FBP_BLOB_TYPE_SEGMENTED
 */
const BLOB_TYPE_SEGMENTED = UNKNOWN;

/**
 * Option to check if Used Blob->type is streamed.
 * @see Blob::$type
 * @var int
 * @cvalue FBP_BLOB_TYPE_STREAMED
 */
const BLOB_TYPE_STREAMED = UNKNOWN;

/**
 * Option to seek blob from start position. Applies only on streamed blob type.
 * @see Blob::seek()
 * @var int
 * @cvalue FBP_BLOB_SEEK_START
 */
const BLOB_SEEK_START = UNKNOWN;

/**
 * Option to seek blob from current position. Applies only on streamed blob type.
 * @see Blob::seek()
 * @var int
 * @cvalue FBP_BLOB_SEEK_CURRENT
 */
const BLOB_SEEK_CURRENT = UNKNOWN;

/**
 * Option to seek blob from end position. Applies only on streamed blob type.
 * @see Blob::seek()
 * @var int
 * @cvalue FBP_BLOB_SEEK_END
 */
const BLOB_SEEK_END = UNKNOWN;

/** @see Service::shutdown() */
enum Shutdown_Mode
{
    /** Only SYSDBA and the owner, many connections */
    case Multi;
    /** Only SYSDBA and the owner, one connection */
    case Single;
    /** Nobody, the server closes the file */
    case Full;
}

/** @see Service::shutdown() */
enum Shutdown_Method
{
    /** Disconnect remaining attachments after the timeout */
    case Force;
    /** Fail if attachments remain after the timeout */
    case Attachments;
    /** Fail if transactions remain after the timeout */
    case Transactions;
}

/** @see Service::online() */
enum Online_Mode
{
    case Normal;
    case Multi;
    case Single;
}

/** @see Service::set_write_mode() */
enum Write_Mode
{
    /** Forced writes on */
    case Sync;
    /** Forced writes off, OS decides when to flush */
    case Async;
}

/** @see Service::set_access_mode() */
enum Access_Mode
{
    case ReadWrite;
    case ReadOnly;
}

/**
 * Ignore checksum errors (gbak -ignore)
 * @see Service::backup(), Service::backup_on_server()
 * @var int
 * @cvalue isc_spb_bkp_ignore_checksums
 */
const BKP_IGNORE_CHECKSUMS = UNKNOWN;

/**
 * Ignore transactions in limbo (gbak -limbo)
 * @see Service::backup(), Service::backup_on_server()
 * @var int
 * @cvalue isc_spb_bkp_ignore_limbo
 */
const BKP_IGNORE_LIMBO = UNKNOWN;

/**
 * Back up metadata only, no data (gbak -metadata)
 * @see Service::backup(), Service::backup_on_server()
 * @var int
 * @cvalue isc_spb_bkp_metadata_only
 */
const BKP_METADATA_ONLY = UNKNOWN;

/**
 * Do not collect garbage during backup (gbak -garbage_collect)
 * @see Service::backup(), Service::backup_on_server()
 * @var int
 * @cvalue isc_spb_bkp_no_garbage_collect
 */
const BKP_NO_GARBAGE_COLLECT = UNKNOWN;

/**
 * Non-transportable (non-XDR) format (gbak -nt)
 * @see Service::backup(), Service::backup_on_server()
 * @var int
 * @cvalue isc_spb_bkp_non_transportable
 */
const BKP_NON_TRANSPORTABLE = UNKNOWN;

/**
 * Back up external tables as regular tables (gbak -convert)
 * @see Service::backup(), Service::backup_on_server()
 * @var int
 * @cvalue isc_spb_bkp_convert
 */
const BKP_CONVERT = UNKNOWN;

/**
 * Do not compress records in the backup (gbak -expand)
 * @see Service::backup(), Service::backup_on_server()
 * @var int
 * @cvalue isc_spb_bkp_expand
 */
const BKP_EXPAND = UNKNOWN;

/**
 * Do not run database triggers (gbak -nodbtriggers)
 * @see Service::backup(), Service::backup_on_server()
 * @var int
 * @cvalue isc_spb_bkp_no_triggers
 */
const BKP_NO_TRIGGERS = UNKNOWN;

/**
 * Compress the backup (gbak -zip)
 * @see Service::backup(), Service::backup_on_server()
 * @var int
 * @cvalue isc_spb_bkp_zip
 */
const BKP_ZIP = UNKNOWN;

/**
 * Direct I/O for the backup file on the server (gbak -direct_io)
 * @see Service::backup(), Service::backup_on_server()
 * @var int
 * @cvalue isc_spb_bkp_direct_io
 */
const BKP_DIRECT_IO = UNKNOWN;

/**
 * Create a new database, fail if it exists (gbak -create). The default
 * @see Service::restore(), Service::restore_on_server()
 * @var int
 * @cvalue isc_spb_res_create
 */
const RES_CREATE = UNKNOWN;

/**
 * Replace the database if it exists (gbak -replace)
 * @see Service::restore(), Service::restore_on_server()
 * @var int
 * @cvalue isc_spb_res_replace
 */
const RES_REPLACE = UNKNOWN;

/**
 * Do not build indexes (gbak -inactive)
 * @see Service::restore(), Service::restore_on_server()
 * @var int
 * @cvalue isc_spb_res_deactivate_idx
 */
const RES_DEACTIVATE_IDX = UNKNOWN;

/**
 * Do not restore shadow definitions (gbak -kill)
 * @see Service::restore(), Service::restore_on_server()
 * @var int
 * @cvalue isc_spb_res_no_shadow
 */
const RES_NO_SHADOW = UNKNOWN;

/**
 * Do not restore validity constraints (gbak -no_validity)
 * @see Service::restore(), Service::restore_on_server()
 * @var int
 * @cvalue isc_spb_res_no_validity
 */
const RES_NO_VALIDITY = UNKNOWN;

/**
 * Commit after each table (gbak -one_at_a_time)
 * @see Service::restore(), Service::restore_on_server()
 * @var int
 * @cvalue isc_spb_res_one_at_a_time
 */
const RES_ONE_AT_A_TIME = UNKNOWN;

/**
 * Fill data pages completely, no reserve (gbak -use_all_space)
 * @see Service::restore(), Service::restore_on_server()
 * @var int
 * @cvalue isc_spb_res_use_all_space
 */
const RES_USE_ALL_SPACE = UNKNOWN;

/**
 * Restore metadata only, no data (gbak -metadata)
 * @see Service::restore(), Service::restore_on_server()
 * @var int
 * @cvalue isc_spb_res_metadata_only
 */
const RES_METADATA_ONLY = UNKNOWN;

/**
 * Direct I/O for the backup file on the server (gbak -direct_io)
 * @see Service::restore(), Service::restore_on_server()
 * @var int
 * @cvalue isc_spb_res_direct_io
 */
const RES_DIRECT_IO = UNKNOWN;

function get_client_version(): float { die; }
function get_client_major_version(): int { die; }
function get_client_minor_version(): int { die; }

class Database
{
    public readonly Connect_Args|Create_Args|null $args;

    /**
     * Do not instantiate this class directly. Use Database::connect() or
     * Database::create() or Database::execute_create() instead.
     */
    private function __construct() {}

    /**
     * @throws Fb_Exception
     */
    static public function connect(Connect_Args $args): Database { die; }

    /**
     * @throws Fb_Exception
     */
    static public function create(Create_Args $args): Database { die; }

    /**
     * @throws Fb_Exception
     */
    static public function execute_create(string $sql): Database { die; }

    /**
     * Wrapper around (new Transaction($this))->start(Transaction_Builder $tb = UNKNOWN);
     * @throws Fb_Exception
     */
    public function start_transaction(Transaction_Builder $tb = UNKNOWN): Transaction { die; }

    public function prepare(Statementable $tr, string $sql): Statement { die; }

    /**
     * @throws Fb_Exception
     */
    public function prepare_scrollable_cursor(Statementable $tr, string $sql): Scrollable_Cursor { die; }

    /**
     * Wrapper around new Transaction($this);
     * @throws Fb_Exception
     */
    public function new_transaction(): Transaction { die; }

    /**
     * @throws Fb_Exception
     */
    public function get_info(): Db_Info { die; }

    /**
     * @throws Fb_Exception
     */
    public function disconnect(): void { die; }

    /**
     * Round trip to the server. False if not connected or the connection is lost.
     */
    public function ping(): bool { die; }

    /**
     * @throws Fb_Exception
     */
    public function drop(): void { die; }

    /**
     * Calls $f(int $count, Event $event) from consume_events() or wait_events()
     * when $name was posted (and committed) since the last call. $count is how
     * many times. Keep the returned Event: freeing it cancels the handler.
     *
     * <code>
     * $ev = $db->on_event("TEST1", function(int $count, Event $ev) {
     *     print "$ev->name posted $count times\n";
     * });
     * while (true) $db->wait_events();
     * </code>
     *
     * @throws Fb_Exception
     */
    public function on_event(string $name, callable $f): Event { die; }

    /**
     * Calls handlers of events posted so far. Never blocks.
     * Returns the number of handlers called.
     * @throws Fb_Exception
     */
    public function consume_events(): int { die; }

    /**
     * Waits up to $timeout_ms (null: forever) for events, then calls their
     * handlers. Returns the number of handlers called: 0 on timeout, when no
     * events are registered, or when interrupted (max_execution_time, signal).
     * @throws Fb_Exception
     */
    public function wait_events(?int $timeout_ms = null): int { die; }

    /**
     * Connect to a transaction in limbo.
     *
     * @see get_limbo_transactions()
     * */
    public function reconnect_transaction(int $id): Transaction { die; }

    /** @return int[] */
    public function get_limbo_transactions(int $max_count): array { die; }
}

/**
 * Distributed transaction coordinator: one transaction over several databases,
 * committed with two-phase commit.
 *
 * new_transaction() for each database, start(), then query through the returned
 * Distributed_Transaction objects. Commit or roll back through Dtc.
 */
class Dtc
{
    /**
     * Not started until start().
     *
     * One transaction per database connection: Firebird routes each statement to
     * the part of the distributed transaction on the statement's connection, so a
     * second one on the same connection would never be used. Throws Fb_Logic_Exception.
     * To include the same database twice, connect to it twice.
     *
     * @throws Fb_Exception
     */
    public function new_transaction(Database $database, ?Transaction_Builder $builder = null): Distributed_Transaction { die; }

    /**
     * Starts all transactions created with new_transaction().
     * @throws Fb_Exception
     */
    public function start(): void { die; }
    public function commit(): void { die; }
    public function commit_ret(): void { die; }
    public function rollback(): void { die; }
    public function rollback_ret(): void { die; }

    /**
     * Prepares all databases for two-phase commit. Firebird records the other
     * participants in RDB$TRANSACTIONS of each database, for gfix limbo recovery.
     * @throws Fb_Exception
     */
    public function prepare_2pc(): void { die; }
}

/**
 * Runs SQL and blobs in a transaction: the query side shared by Transaction and
 * Distributed_Transaction. Transaction control is in Transaction and Dtc.
 */
abstract class Statementable
{
    /** @virtual */
    public readonly int $id;
    public readonly Database $database;

    public function query(string $sql, mixed ...$bind_args): Statement { die; }
    public function prepare(string $sql): Statement { die; }

    /**
     * Prepares and opens a scrollable cursor. Only for statements that return
     * a cursor: SELECT, EXECUTE BLOCK with SUSPEND, multi-row DML RETURNING.
     * @throws Fb_Exception
     */
    public function open_scrollable_cursor(string $sql, mixed ...$bind_args): Scrollable_Cursor { die; }

    /**
     * @throws Fb_Exception
     */
    public function prepare_scrollable_cursor(string $sql): Scrollable_Cursor { die; }
    public function open_blob(Blob_Id $id): Blob { die; }
    public function create_blob(): Blob { die; }

    /**
     * Execute w/o prepare step. Will initialize $this in case of SET TRANSACTION.
     * In a Distributed_Transaction SET TRANSACTION, COMMIT and ROLLBACK are refused.
     */
    public function execute(string $sql): void { die; }
}

/**
 * Transaction of a Dtc on one database. Commit, roll back and prepare through Dtc.
 */
class Distributed_Transaction extends Statementable
{
    /** Created by Dtc::new_transaction() */
    private function __construct() {}
}

// TODO: auto commit/rollback flag?
class Transaction extends Statementable
{
    public function __construct(Database $database) {}
    public function start(Transaction_Builder $builder = UNKNOWN): void { die; }
    public function commit(): void { die; }
    public function commit_ret(): void { die; }
    public function rollback(): void { die; }
    public function rollback_ret(): void { die; }

    /**
     * Prepares transaction for two-phase commit.
     * */
    public function prepare_2pc(): void { die; }
}

class Statement
{
    /** @virtual */
    public readonly string $name;
    /** @virtual */
    public readonly int $in_vars_count;
    /** @virtual */
    public readonly int $out_vars_count;

    public readonly Database $database;

    private function __construct() {}

    /**
     * Fetch row as object.
     *
     * Returns an object with the row information, or null if there are no more rows.
     * Date/time columns are DateTime objects:
     * zone-less values in date.timezone, TIME values on today's date.
     * Errors throw Fb_Exception.
     *
     * @see set_fetch_flags()
     * */
    public function fetch_object(): ?object { die; }

    /**
     * Fetch row as associative array.
     *
     * Returns an array with the row information, or null if there are no more rows.
     * Date/time columns are DateTime objects:
     * zone-less values in date.timezone, TIME values on today's date.
     * Errors throw Fb_Exception.
     *
     * @see set_fetch_flags()
     * */
    public function fetch_array(): ?array { die; }

    /**
     * Fetch row as indexed array.
     *
     * Returns an array with the row information, or null if there are no more rows.
     * Date/time columns are DateTime objects:
     * zone-less values in date.timezone, TIME values on today's date.
     * Errors throw Fb_Exception.
     *
     * @see set_fetch_flags()
     * */
    public function fetch_row(): ?array { die; }

    /**
     * Flags for subsequent fetch calls, replaces previous ones.
     *
     * @see FETCH_BLOB_TEXT
     * @see FETCH_DATETIME_TICKS
     * */
    public function set_fetch_flags(int $flags): static { die; }

    /**
     * IStatement::execute() / openCursor() in the given transaction. Rows
     * fetched afterwards belong to it.
     * @throws Fb_Exception
     */
    public function execute(Statementable $tr, mixed ...$bind_args): void { die; }
    public function close_cursor(): void { die; }
    public function free(): void { die; }

    /**
     * Gets information about inbound variable from a statement.
     *
     * @see $num_vars_in
     * */
    public function get_var_info_in(int $num): Var_Info { die; }

    /**
     * Gets information about outbound variable from a statement.
     *
     * @see $num_vars_out
     * */
    public function get_var_info_out(int $num): Var_Info { die; }

    /**
     * Record counts of the last execution. One server round trip per call.
     * @throws Fb_Exception
     */
    public function get_statistics(): Statement_Statistics { die; }

    /**
     * Execution plan text. Empty if none.
     * @throws Fb_Exception
     */
    public function get_plan(bool $detailed = true): string { die; }

    /**
     * Cancel later executions of this statement that run longer than $ms milliseconds.
     * 0 means no limit of its own. The connection or server limit still applies.
     * @throws Fb_Exception
     */
    public function set_timeout(int $ms): void { die; }

    /**
     * Timeout set with set_timeout(), in milliseconds. 0 if none.
     * @throws Fb_Exception
     */
    public function get_timeout(): int { die; }

    /**
     * IStatement::createBatch(). Unset Batch_Args properties keep Firebird defaults.
     * @throws Fb_Exception
     */
    public function create_batch(?Batch_Args $args = null): Batch { die; }

    /**
     * Set a cursor name for a dynamic request.
     *
     * To be able to use the WHERE CURRENT OF clause in DSQL, the cursor name
     * needs to be set on the statement handle before executing the statement.
     *
     * SELECT 0 FROM TEST_TABLE WHERE ID < 67 FOR UPDATE;
     *
     * UPDATE TEST_TABLE SET FIELD_1 = ? WHERE CURRENT OF my_cursor_name;
     *
     * */
    public function set_name(string $name): bool { die; }
}

/**
 * Rows are buffered on the client and sent with execute(). Strings bound to
 * blob columns are added to the batch. The batch stops working once its
 * statement is freed.
 */
class Batch
{
    public readonly Statement $statement;

    private function __construct() {}

    /**
     * One row.
     * @throws Fb_Exception
     */
    public function add(mixed ...$bind_args): void { die; }

    /**
     * Many rows, each an array of values. A bad value adds none of them.
     * @throws Fb_Exception
     */
    public function add_array(array $rows): void { die; }

    /**
     * Runs the rows added so far. The batch is empty afterwards.
     * @throws Fb_Exception
     */
    public function execute(Statementable $tr): Batch_Result { die; }

    /** Drops the rows added so far */
    public function cancel(): void { die; }
    public function free(): void { die; }
}

/**
 * Server caches fetched rows, so it can scroll in both directions. Fetch
 * methods return null when positioned before the first or after the last row,
 * the cursor stays open.
 *
 * TODO: fetch_row/fetch_array style
 *
 * @see set_fetch_flags()
 */
class Scrollable_Cursor
{
    public readonly Database $database;

    private function __construct() {}

    /**
     * (Re)opens the cursor in the given transaction.
     * @throws Fb_Exception
     */
    public function execute(Statementable $tr, mixed ...$bind_args): void { die; }

    /** @see Statement::set_fetch_flags() */
    public function set_fetch_flags(int $flags): static { die; }

    public function fetch_next(): ?object { die; }
    public function fetch_prior(): ?object { die; }
    public function fetch_first(): ?object { die; }
    public function fetch_last(): ?object { die; }

    /** 1-based, negative counts from the end, 0 positions before the first row */
    public function fetch_absolute(int $position): ?object { die; }
    public function fetch_relative(int $offset): ?object { die; }

    public function is_bof(): bool { die; }
    public function is_eof(): bool { die; }

    /** Server reads the whole result to count it */
    public function count(): int { die; }

    public function close(): void { die; }
}

class Blob
{
    /** @virtual */
    public readonly int $num_segments;
    /** @virtual */
    public readonly int $max_segment;
    /** @virtual */
    public readonly int $total_length;
    /** @virtual */
    public readonly int $type;
    /** @virtual */
    public readonly int $position;
    /** @virtual */
    public readonly bool $is_writable;
    public readonly Statementable $transaction;

    public function __construct(Statementable $tr) {}
    public function id(): Blob_Id { die; }
    public function create(): void { die; }
    public function open(Blob_Id $id): void { die; }
    public function close(): void { die; }
    public function cancel(): void { die; }
    public function get(int $max_len = 0): string { die; }
    public function put(string $data): void { die; }
    public function seek(int $offset, int $mode): int { die; }
}

/**
 * Handler of one event name, see Database::on_event().
 * Freeing it cancels the handler.
 */
final class Event
{
    public readonly Database $database;
    public readonly string $name;

    private function __construct() {}

    /** Stops the handler. Does nothing if already stopped. */
    public function cancel(): void { die; }
}

class Service
{
    public readonly Service_Connect_Args $args;

    /**
     * Do not instantiate this class directly. Use Service::connect() instead.
     */
    private function __construct() {}

    public static function connect(Service_Connect_Args $args): Service { die; }
    public function disconnect(): void { die; }
    public function get_server_info(): Server_Info { die; }
    public function get_db_info(): Server_Db_Info { die; }

    /**
     * Streams a backup to a local stream. No verbose output (Firebird limit).
     * Disconnects on error. FB5 bug: later verbose output on this connection is lost.
     *
     * @param resource $stream writable
     * @param int $options BKP_* flags
     */
    public function backup(string $dbname, $stream, int $options = 0): void { die; }

    /**
     * Restores from a local stream. Throwing from $progress stops it. Disconnects on error.
     *
     * @param resource $stream readable
     * @param int $options RES_* flags
     * @param callable|null $progress gets gbak output, line by line
     */
    public function restore($stream, string $dbname, int $options = 0, ?callable $progress = null): void { die; }

    /**
     * Backs up to a file on the server. Disconnects on error, the backup keeps running.
     *
     * @param int $options BKP_* flags
     * @param callable|null $progress gets gbak output, line by line
     */
    public function backup_on_server(string $dbname, string $bkp_file, int $options = 0, ?callable $progress = null): void { die; }

    /**
     * Restores from a file on the server. Disconnects on error, the restore keeps running.
     *
     * @param int $options RES_* flags
     * @param callable|null $progress gets gbak output, line by line
     */
    public function restore_on_server(string $bkp_file, string $dbname, int $options = 0, ?callable $progress = null): void { die; }

    /**
     * Shuts the database down. Disconnects on error.
     *
     * @param int $timeout seconds to wait before $method applies, 0-32767
     */
    public function shutdown(string $dbname, Shutdown_Method $method, int $timeout,
        Shutdown_Mode $mode = \FireBird\Shutdown_Mode::Multi): void { die; }

    /** Brings the database (partly) back online. Disconnects on error. */
    public function online(string $dbname, Online_Mode $mode = \FireBird\Online_Mode::Normal): void { die; }

    /**
     * Sets the database page cache size. Disconnects on error.
     *
     * @param int $buffers pages, 0 = server default
     */
    public function set_page_buffers(string $dbname, int $buffers): void { die; }

    /**
     * Sets the automatic sweep interval. Disconnects on error.
     *
     * @param int $interval transactions, 0 = disable auto-sweep
     */
    public function set_sweep_interval(string $dbname, int $interval): void { die; }

    /** Turns forced writes on or off. Disconnects on error. */
    public function set_write_mode(string $dbname, Write_Mode $mode): void { die; }

    /** Makes the database read-only or read-write. Disconnects on error. */
    public function set_access_mode(string $dbname, Access_Mode $mode): void { die; }

    /** Sweeps the database (gfix -sweep). Disconnects on error. */
    public function sweep(string $dbname): void { die; }

    /**
     * Writes firebird.log from the server to a local stream. Disconnects on error.
     *
     * @param resource $stream writable
     */
    public function get_server_log($stream): void { die; }

    /**
     * Reads firebird.log from the server. Disconnects on error.
     *
     * @param callable $line gets the log, line by line
     */
    public function get_server_log_lines(callable $line): void { die; }

    // MAYBE
    // isc_action_svc_trace_start, isc_action_svc_trace_stop, isc_action_svc_trace_suspend, isc_action_svc_trace_resume, isc_action_svc_trace_list
    // isc_action_svc_nbak, isc_action_svc_nrest, isc_action_svc_nfix
    // isc_action_svc_validate
    // - **Filters:** include/exclude patterns for tables and indexes (`val_tab_incl/excl`, `val_idx_incl/excl`). They use `SIMILAR TO` syntax and are case-insensitive.
    // - **Lock timeout:** `val_lock_timeout`, in seconds, default 10. A table whose lock can't be taken in time is skipped and the output says so.
    // - **Output:** the result is text only, with timestamped lines like "Relation 128 (T1) is ok" or "Error: ..." ([validation.cpp](/usr/src/Firebird-5.0.3.1683-0-source/src/jrd/validation.cpp)). There's no status code for corruption, and the output is sent even without verbose.
    // isc_spb_rpr_recover_two_phase:
    // isc_spb_rpr_par_workers:
}

/**
 * Transaction builder
 */
class Transaction_Builder
{
    /** @virtual */
    public readonly bool $is_read_only;
    /** @virtual */
    public readonly bool $is_ignore_limbo;
    /** @virtual */
    public readonly bool $is_auto_commit;
    /** @virtual */
    public readonly bool $is_no_auto_undo;
    /** @virtual */
    public readonly int $isolation_mode;
    /** @virtual */
    public readonly int $lock_timeout;
    /** @virtual */
    public readonly int $snapshot_at_number;

    /** Snapshot isolation, wait forever */
    public function __construct() {}

    public function read_only(bool $enable = true): Transaction_Builder { die; }
    public function ignore_limbo(bool $enable = true): Transaction_Builder { die; }
    public function auto_commit(bool $enable = true): Transaction_Builder { die; }
    public function no_auto_undo(bool $enable = true): Transaction_Builder { die; }

    /**
     * Lock resolution mode (WAIT, NO WAIT) with an optional LOCK TIMEOUT specification
     *
     * @param int $lock_timeout -1 wait forever (default), 0 no wait, 1-32767 sets lock timeout in seconds
     */
    public function wait(int $lock_timeout = -1): Transaction_Builder { die; }

    // | RESTART REQUESTS // The exact semantics and effects of this clause are not clear, and we recommend you do not use this clause.

    /** @cvalue FBP_RESERVE_SHARED_READ */
    public const int SHARED_READ = UNKNOWN;
    /** @cvalue FBP_RESERVE_PROTECTED_READ */
    public const int PROTECTED_READ = UNKNOWN;
    /** @cvalue FBP_RESERVE_SHARED_WRITE */
    public const int SHARED_WRITE = UNKNOWN;
    /** @cvalue FBP_RESERVE_PROTECTED_WRITE */
    public const int PROTECTED_WRITE = UNKNOWN;

    /**
     * RESERVING clause: lock a table when the transaction starts.
     * One mode per table, calling again for the same table replaces it.
     *
     * @param string $table Exact table name, not uppercased: "t1" does not find T1
     * @param int $mode Transaction_Builder::SHARED_READ (default), PROTECTED_READ, SHARED_WRITE or PROTECTED_WRITE
     */
    public function reserving_table(string $table, int $mode = Transaction_Builder::SHARED_READ): Transaction_Builder { die; }

    /**
     * Isolation Level SNAPSHOT - the default level. Also known as "concurrency"
     */
    public function isolation_snapshot(int $at_number = 0): Transaction_Builder { die; }
    public function isolation_snapshot_table_stability(): Transaction_Builder { die; }
    public function isolation_read_committed_record_version(): Transaction_Builder { die; }
    public function isolation_read_committed_no_record_version(): Transaction_Builder { die; }
    public function isolation_read_committed_read_consistency(): Transaction_Builder { die; }
    public function dump_state(): void {}
}

class Server_Info
{
    public string $server_version;
    public string $implementation;
    public string $get_env;
    public string $get_env_lock;
    public string $get_env_msg;
    public string $user_dbpath;
}

class Server_Db_Info
{
    public int $num_att;
    public int $num_db;

    /** @var string[] */
    public array $databases;
}

/**
 * One entry of the status Firebird returned with an error.
 */
final class Fb_Status_Item
{
    /** Firebird error code, e.g. 335544665 (isc_unique_key_violation). 0 for OS and pre-formatted messages */
    public readonly int $code;
    public readonly string $message;
}

class Db_Info
{
    public int $reads;
    public int $writes;
    public int $fetches;
    public int $marks;

    public int $page_size;
    public int $num_buffers;
    public int $current_memory;
    public int $max_memory;

    public int $allocation;
    public int $attachment_id;

    public array $isc_version;
    public array $firebird_version;

    public int $sweep_interval;
    public int $ods_version;
    public int $ods_minor_version;
    public int $no_reserve;

    public int $forced_writes;
    public int $set_page_buffers;
    public int $db_sql_dialect;
    public int $db_read_only;
    public int $db_size_in_pages;

    public int $oldest_transaction;
    public int $oldest_active;
    public int $oldest_snapshot;
    public int $next_transaction;

    public int $creation_date;
    public int $db_file_size;
    public int $pages_used;
    public int $pages_free;

    public int $ses_idle_timeout_db;
    public int $ses_idle_timeout_att;
    public int $ses_idle_timeout_run;
    public int $conn_flags;

    public string $crypt_key;
    public int $crypt_state;
    public int $statement_timeout_db;
    public int $statement_timeout_att;
    public int $protocol_version;
    public string $crypt_plugin;
    public string $wire_crypt;

    public int $next_attachment;
    public int $next_statement;
    public string $db_guid;

    public int $replica_mode;
    public string $username;
    public string $sqlrole;
    public int $parallel_workers;

    // Remote connections only
    public int $wire_out_packets;
    public int $wire_in_packets;
    public int $wire_out_bytes;
    public int $wire_in_bytes;
    public int $wire_snd_packets;
    public int $wire_rcv_packets;
    public int $wire_snd_bytes;
    public int $wire_rcv_bytes;
    public int $wire_roundtrips;
}

class Var_Info
{
    public string $field;
    public string $alias;
    public string $relation;
    public string $type_str;
    public int $type;
    public int $subtype;
    public int $length;
    public int $scale;
    public bool $is_nullable;
}

final class Statement_Statistics
{
    public readonly int $insert_count;
    public readonly int $update_count;
    public readonly int $delete_count;
    public readonly int $select_count;
    public readonly int $affected_count; // insert + update + delete
}

final class Batch_Args
{
    /** Keep going after a failed row */
    public bool $multi_error;
    /** Rows affected for each row; otherwise Batch_Result::$counts holds -2 */
    public bool $record_counts;
    public int $buffer_bytes_size;
    /** How many errors keep their details */
    public int $detailed_errors;
}

final class Batch_Result
{
    /** Per row: rows affected, -1 failed, -2 succeeded without count */
    public readonly array $counts;
    /** @var Fb_Server_Exception[] row index => error */
    public readonly array $errors;
}

class Blob_Id
{
    private function __construct() {}
    public function __toString(): string { die; }
    public static function from_str(string $id): Blob_Id { die; }
}

final class Connect_Args
{
    public string $database;
    public string $user_name;
    public string $password;
    public string $role_name;
    public string $charset;
    public int $num_buffers;
    public int $timeout;
}

final class Create_Args
{
    public string $database;
    public string $user_name;
    public string $password;
    public string $set_db_charset;
    public int $sweep_interval;
    public int $set_page_buffers;
    public int $page_size;
    public bool $force_write;
    public bool $overwrite;
    public int $timeout;
}

final class Service_Connect_Args
{
    public string $service_name;
    public string $user_name;
    public string $password;
}

class Fb_Exception extends \Exception
{
    public readonly string $file_ext;
    public readonly int $line_ext;
}

/**
 * A value was rejected before reaching the server: wrong type or out of range.
 */
final class Fb_Value_Exception extends Fb_Exception {}

/**
 * Wrong call: invalid or closed object, wrong order or state, objects from different connections.
 */
final class Fb_Logic_Exception extends Fb_Exception {}

/**
 * Error returned by Firebird. $code is the first Firebird error code.
 */
final class Fb_Server_Exception extends Fb_Exception
{
    /**
     * Five characters: SQL class (2) and subclass (3), e.g. "23000".
     * @link https://firebirdsql.org/file/documentation/html/en/refdocs/fblangref50/firebird-50-language-reference.html#fblangref50-appx02-sqlstates
     */
    public readonly string $sqlstate;

    /** @var Fb_Status_Item[] */
    public readonly array $status;

    /** @var Fb_Status_Item[] */
    public readonly array $warnings;
}
