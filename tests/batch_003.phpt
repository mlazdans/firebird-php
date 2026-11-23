--TEST--
Batch: blob columns from string, Blob_Id and Blob
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

(function(){
    $t = init_tmp_db()->start_transaction();
    $t->execute("CREATE TABLE BT (ID INTEGER, B BLOB SUB_TYPE TEXT)");
    $t->commit_ret();

    $blob = new \FireBird\Blob($t);
    $blob->create();
    $blob->put("from blob");
    $blob->close();

    $q = $t->prepare("INSERT INTO BT (ID, B) VALUES (?, ?)");
    $b = $q->create_batch();
    $b->add(1, "from string");
    $b->add(2, $blob->id());
    $b->add_array([[3, $blob], [4, null], [5, str_repeat("x", 100000)]]);
    var_dump($b->execute($t)->errors);

    $q = $t->query("SELECT ID, B FROM BT ORDER BY ID");
    $q->set_fetch_flags(\FireBird\FETCH_BLOB_TEXT);
    while ($r = $q->fetch_row()) {
        var_dump($r[0], is_string($r[1]) && strlen($r[1]) > 20 ? strlen($r[1]) : $r[1]);
    }

    $t->rollback();
})();

?>
--EXPECT--
array(0) {
}
int(1)
string(11) "from string"
int(2)
string(9) "from blob"
int(3)
string(9) "from blob"
int(4)
NULL
int(5)
int(100000)
