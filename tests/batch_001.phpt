--TEST--
Batch: add(), add_array(), record_counts, reuse after execute
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

(function(){
    $t = init_tmp_db()->start_transaction();
    $t->execute("CREATE TABLE BT (ID INTEGER NOT NULL PRIMARY KEY, S VARCHAR(10))");
    $t->commit_ret();

    $q = $t->prepare("INSERT INTO BT (ID, S) VALUES (?, ?)");

    // Firebird defaults: no record counts
    $b = $q->create_batch();
    $b->add(1, "a");
    $b->add_array([[2, "b"], [3, null]]);
    var_dump($b->execute($t)->counts);

    // Empty after execute
    var_dump($b->execute($t)->counts);
    $b->free();

    $args = new \FireBird\Batch_Args;
    $args->record_counts = true;
    $b = $q->create_batch($args);
    $b->add_array([[4, "d"], [5, "e"]]);
    $r = $b->execute($t);
    var_dump($r->counts, $r->errors);

    // Dropped rows are not executed
    $b->add(6, "f");
    $b->cancel();
    $b->add_array([]);
    var_dump($b->execute($t)->counts);

    $q = $t->query("SELECT ID, S FROM BT ORDER BY ID");
    while ($r = $q->fetch_row()) {
        var_dump($r);
    }

    $t->rollback();
})();

?>
--EXPECT--
array(3) {
  [0]=>
  int(-2)
  [1]=>
  int(-2)
  [2]=>
  int(-2)
}
array(0) {
}
array(2) {
  [0]=>
  int(1)
  [1]=>
  int(1)
}
array(0) {
}
array(0) {
}
array(2) {
  [0]=>
  int(1)
  [1]=>
  string(1) "a"
}
array(2) {
  [0]=>
  int(2)
  [1]=>
  string(1) "b"
}
array(2) {
  [0]=>
  int(3)
  [1]=>
  NULL
}
array(2) {
  [0]=>
  int(4)
  [1]=>
  string(1) "d"
}
array(2) {
  [0]=>
  int(5)
  [1]=>
  string(1) "e"
}
