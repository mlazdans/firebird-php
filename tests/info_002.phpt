--TEST--
Database::get_info(): values match MON$DATABASE / context, counters are consistent, wire stats
--SKIPIF--
<?php
include("skipif.inc");
require_once("config.inc");
if (empty(\FireBirdTests\Config::$host)) print "skip wire stats need a remote connection";
?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

(function(){
    $db = init_tmp_db("", true, false);
    $t = $db->start_transaction();
    $info = $db->get_info();

    print "--- every Db_Info property is filled\n";
    $props = array_map(fn($p) => $p->getName(), (new \ReflectionClass(\FireBird\Db_Info::class))->getProperties());
    var_dump(array_values(array_diff($props, array_keys(get_object_vars($info)))));

    print "--- matches MON\$DATABASE\n";
    $m = $t->query("SELECT * FROM MON\$DATABASE")->fetch_object();
    var_dump(
        $info->page_size === $m->{'MON$PAGE_SIZE'},
        $info->ods_version === $m->{'MON$ODS_MAJOR'},
        $info->ods_minor_version === $m->{'MON$ODS_MINOR'},
        $info->db_sql_dialect === $m->{'MON$SQL_DIALECT'},
        $info->db_read_only === $m->{'MON$READ_ONLY'},
        $info->forced_writes === $m->{'MON$FORCED_WRITES'},
        $info->sweep_interval === $m->{'MON$SWEEP_INTERVAL'},
        $info->no_reserve === ($m->{'MON$RESERVE_SPACE'} ? 0 : 1),
        $info->crypt_state === $m->{'MON$CRYPT_STATE'},
        $info->replica_mode === $m->{'MON$REPLICA_MODE'},
        $info->db_guid === $m->{'MON$GUID'},
        $info->oldest_transaction === $m->{'MON$OLDEST_TRANSACTION'},
        $info->oldest_active === $m->{'MON$OLDEST_ACTIVE'},
        $info->oldest_snapshot === $m->{'MON$OLDEST_SNAPSHOT'},
        $info->next_transaction === $m->{'MON$NEXT_TRANSACTION'},
    );

    print "--- matches the attachment context\n";
    $c = $t->query("SELECT CURRENT_CONNECTION AS ID, CURRENT_USER AS U, CURRENT_ROLE AS R FROM RDB\$DATABASE")->fetch_object();
    var_dump(
        $info->attachment_id === $c->ID,
        $info->username === $c->U,
        $info->sqlrole === $c->R,
    );

    print "--- fixed by the test setup\n";
    var_dump($info->page_size, $info->db_sql_dialect, $info->ods_version, $info->db_read_only);

    print "--- counters are consistent\n";
    var_dump(
        $info->oldest_transaction <= $info->oldest_active,
        $info->oldest_active <= $info->next_transaction,
        $info->pages_used + $info->pages_free <= $info->db_size_in_pages,
        $info->attachment_id <= $info->next_attachment,
    );

    print "--- wire stats: one get_info() is one roundtrip, counters only grow\n";
    $a = $db->get_info();
    $b = $db->get_info();
    var_dump($b->wire_roundtrips - $a->wire_roundtrips);
    foreach (['out_packets', 'in_packets', 'out_bytes', 'in_bytes', 'snd_packets', 'rcv_packets', 'snd_bytes', 'rcv_bytes'] as $k) {
        if ($b->{"wire_$k"} <= $a->{"wire_$k"}) print "wire_$k did not grow\n";
    }

    $t->commit();
})();
?>
--EXPECT--
--- every Db_Info property is filled
array(0) {
}
--- matches MON$DATABASE
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
--- matches the attachment context
bool(true)
bool(true)
bool(true)
--- fixed by the test setup
int(16384)
int(3)
int(13)
int(0)
--- counters are consistent
bool(true)
bool(true)
bool(true)
bool(true)
--- wire stats: one get_info() is one roundtrip, counters only grow
int(1)
