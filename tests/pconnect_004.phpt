--TEST--
Database::pconnect(): a full pool closes its oldest idle connection to make room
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

    // Different args, different pool key
    $args2 = clone $args;
    $args2->num_buffers = 100;

    $conn_id = function(\FireBird\Database $p): int {
        $t = $p->start_transaction();
        $id = $t->query("SELECT CURRENT_CONNECTION FROM RDB\$DATABASE")->fetch_row()[0];
        $t->commit();
        return $id;
    };

    $is_attached = function(int $id) use ($db): bool {
        $t = $db->start_transaction();
        $n = $t->query("SELECT COUNT(*) FROM MON\$ATTACHMENTS WHERE MON\$ATTACHMENT_ID = $id")->fetch_row()[0];
        $t->commit();
        return $n > 0;
    };

    $p = \FireBird\Database::pconnect($args);
    $id1 = $conn_id($p);
    unset($p);
    var_dump($is_attached($id1));

    $p = \FireBird\Database::pconnect($args2);
    $id2 = $conn_id($p);
    var_dump($id2 !== $id1);
    var_dump($is_attached($id1));
    unset($p);

    $t = $db->start_transaction();
    $t->execute("DELETE FROM MON\$ATTACHMENTS WHERE MON\$ATTACHMENT_ID = $id2");
    $t->commit();
})();

?>
--EXPECT--
bool(true)
bool(true)
bool(false)
