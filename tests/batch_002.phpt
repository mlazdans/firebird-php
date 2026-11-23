--TEST--
Batch: server errors with and without multi_error, rejected values add no rows
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

(function(){
    $t = init_tmp_db()->start_transaction();
    $t->execute("CREATE TABLE BT (ID INTEGER NOT NULL PRIMARY KEY)");
    $t->commit_ret();

    $q = $t->prepare("INSERT INTO BT (ID) VALUES (?)");
    $args = new \FireBird\Batch_Args;
    $args->record_counts = true;

    // Stops at the first failed row
    $b = $q->create_batch($args);
    $b->add_array([[1], [1], [2]]);
    $r = $b->execute($t);
    var_dump($r->counts);
    foreach ($r->errors as $i => $e) {
        var_dump($i, get_class($e), $e->getCode());
    }
    $b->free();

    $args->multi_error = true;
    $b = $q->create_batch($args);
    $b->add_array([[3], [1], [4], [1]]);
    $r = $b->execute($t);
    var_dump($r->counts, array_keys($r->errors));

    // Checked before anything is added
    try {
        $b->add_array([[5], [true]]);
    } catch (\FireBird\Fb_Value_Exception $e) {
        var_dump($e->getMessage());
    }
    try {
        $b->add_array([[5], 6]);
    } catch (\FireBird\Fb_Value_Exception $e) {
        var_dump($e->getMessage());
    }
    try {
        $b->add(5, 6);
    } catch (\FireBird\Fb_Logic_Exception $e) {
        var_dump($e->getMessage());
    }
    var_dump($b->execute($t)->counts);

    $t->rollback();
})();

?>
--EXPECT--
array(2) {
  [0]=>
  int(1)
  [1]=>
  int(-1)
}
int(1)
string(28) "FireBird\Fb_Server_Exception"
int(335544665)
array(4) {
  [0]=>
  int(1)
  [1]=>
  int(-1)
  [2]=>
  int(1)
  [3]=>
  int(-1)
}
array(2) {
  [0]=>
  int(1)
  [1]=>
  int(3)
}
string(61) "Row 1: Argument 1: type mismatch 'bool' to SQL type 'INTEGER'"
string(32) "Row 1: array expected, int given"
string(38) "Statement expects 1 arguments, 2 given"
array(0) {
}
