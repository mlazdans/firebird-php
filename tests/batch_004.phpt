--TEST--
Batch: statement lifetime, one batch per statement, free, disconnect
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

(function(){
    $db = init_tmp_db();
    $t = $db->start_transaction();
    $t->execute("CREATE TABLE BT (ID INTEGER)");
    $t->commit_ret();

    // The batch keeps its statement object alive
    $b = $t->prepare("INSERT INTO BT (ID) VALUES (?)")->create_batch();
    $b->add(1);
    var_dump($b->execute($t)->counts);

    // One batch per statement
    try {
        $b->statement->create_batch();
    } catch (\FireBird\Fb_Logic_Exception $e) {
        var_dump($e->getMessage());
    }

    // Freeing the statement breaks the batch
    $b->add(2);
    $b->statement->free();
    try {
        $b->execute($t);
    } catch (\FireBird\Fb_Logic_Exception $e) {
        var_dump($e->getMessage());
    }

    $q = $t->prepare("INSERT INTO BT (ID) VALUES (?)");
    $b = $q->create_batch();
    $b->free();
    try {
        $b->add(3);
    } catch (\FireBird\Fb_Logic_Exception $e) {
        var_dump($e->getMessage());
    }
    try {
        $b->free();
    } catch (\FireBird\Fb_Logic_Exception $e) {
        var_dump($e->getMessage());
    }

    // A freed batch makes room for a new one
    $b = $q->create_batch();
    $b->add(3);
    var_dump($b->execute($t)->counts);

    // Disconnect with a batch still open
    $args = new \FireBird\Connect_Args;
    args_apply_defaults($args);
    $args->database = $db->args->database;
    $db2 = \FireBird\Database::connect($args);
    $t2 = $db2->start_transaction();
    $b = $t2->prepare("INSERT INTO BT (ID) VALUES (?)")->create_batch();
    $b->add(4);
    $t2->commit();
    $db2->disconnect();
    try {
        $b->add(4);
    } catch (\FireBird\Fb_Logic_Exception $e) {
        var_dump(get_class($e));
    }

    $t->rollback();
})();

?>
--EXPECT--
array(1) {
  [0]=>
  int(-2)
}
string(44) "Statement already has a batch: free it first"
string(38) "Statement of this batch has been freed"
string(20) "Batch has been freed"
string(20) "Batch has been freed"
array(1) {
  [0]=>
  int(-2)
}
string(27) "FireBird\Fb_Logic_Exception"
