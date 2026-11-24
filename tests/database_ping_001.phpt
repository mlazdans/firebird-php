--TEST--
Database::ping()
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

(function(){
    $db = init_tmp_db();
    var_dump($db->ping());

    $args = new \FireBird\Connect_Args;
    args_apply_defaults($args);
    $args->database = $db->args->database;
    $db2 = \FireBird\Database::connect($args);
    var_dump($db2->ping());

    // Kill the second connection from the first
    $t = $db2->start_transaction();
    $id = $t->query("SELECT CURRENT_CONNECTION FROM RDB\$DATABASE")->fetch_row()[0];
    $t->commit();
    $t = $db->start_transaction();
    $t->execute("DELETE FROM MON\$ATTACHMENTS WHERE MON\$ATTACHMENT_ID = $id");
    $t->commit();

    var_dump($db2->ping());
    var_dump($db->ping());

    $db3 = \FireBird\Database::connect($args);
    $db3->disconnect();
    var_dump($db3->ping());
})();

?>
--EXPECT--
bool(true)
bool(true)
bool(false)
bool(true)
bool(false)
