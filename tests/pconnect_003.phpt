--TEST--
Database::pconnect(): a pooled connection lost while idle is replaced
--SKIPIF--
<?php include("skipif.inc"); ?>
--INI--
firebird.max_persistent=1
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

(function(){
    $db = init_tmp_db();

    $args = new \FireBird\Connect_Args;
    args_apply_defaults($args);
    $args->database = $db->args->database;

    $conn_id = function(\FireBird\Database $p): int {
        $t = $p->start_transaction();
        $id = $t->query("SELECT CURRENT_CONNECTION FROM RDB\$DATABASE")->fetch_row()[0];
        $t->commit();
        return $id;
    };

    $kill = function(int $id) use ($db) {
        $t = $db->start_transaction();
        $t->execute("DELETE FROM MON\$ATTACHMENTS WHERE MON\$ATTACHMENT_ID = $id");
        $t->commit();
    };

    $p = \FireBird\Database::pconnect($args);
    $id1 = $conn_id($p);
    unset($p);

    // Lost while idle in the pool: max_persistent=1 must not count it any more
    $kill($id1);

    $p = \FireBird\Database::pconnect($args);
    var_dump($p->ping());
    $id2 = $conn_id($p);
    var_dump($id2 !== $id1);
    unset($p);

    $kill($id2);
})();

?>
--EXPECT--
bool(true)
bool(true)
