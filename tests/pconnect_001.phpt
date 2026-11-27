--TEST--
Database::pconnect(): reuse, session reset, guards, pool limit
--SKIPIF--
<?php include("skipif.inc"); ?>
--INI--
firebird.max_persistent=2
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

    var_dump($db->is_persistent());

    // Leave session state and an uncommitted insert behind
    $p = \FireBird\Database::pconnect($args);
    var_dump($p->is_persistent());
    $id1 = $conn_id($p);
    $t = $p->start_transaction();
    $t->query("SELECT RDB\$SET_CONTEXT('USER_SESSION', 'K', 'V') FROM RDB\$DATABASE")->fetch_row();
    $t->execute("INSERT INTO TEST1 (I, C) VALUES (2, 'uncommitted')");
    unset($t, $p);

    hl("reused, rolled back and reset");
    $p = \FireBird\Database::pconnect($args);
    var_dump($conn_id($p) === $id1);
    $t = $p->start_transaction();
    var_dump($t->query("SELECT RDB\$GET_CONTEXT('USER_SESSION', 'K') FROM RDB\$DATABASE")->fetch_row()[0]);
    var_dump($t->query("SELECT COUNT(*) FROM TEST1 WHERE I = 2")->fetch_row()[0]);
    $t->commit();
    unset($t);

    hl("guards");
    foreach (['disconnect', 'drop'] as $m) {
        try {
            $p->$m();
        } catch (\FireBird\Fb_Logic_Exception $e) {
            print $e->getMessage() . "\n";
        }
    }

    hl("pool limit");
    $p2 = \FireBird\Database::pconnect($args);
    $id2 = $conn_id($p2);
    var_dump($id2 !== $id1);
    try {
        \FireBird\Database::pconnect($args);
    } catch (\FireBird\Fb_Logic_Exception $e) {
        print $e->getMessage() . "\n";
    }
    unset($p, $p2);

    // Idle pooled connections would block drop at shutdown
    $t = $db->start_transaction();
    $t->execute("DELETE FROM MON\$ATTACHMENTS WHERE MON\$ATTACHMENT_ID IN ($id1, $id2)");
    $t->commit();
})();

?>
--EXPECT--
bool(false)
bool(true)
======================== reused, rolled back and reset =========================
bool(true)
NULL
int(0)
==================================== guards ====================================
Cannot disconnect a persistent connection
Cannot drop database over a persistent connection
================================== pool limit ==================================
bool(true)
Too many persistent connections (firebird.max_persistent=2)
