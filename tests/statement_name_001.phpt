--TEST--
Statement::set_name()
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

(function(){
    $db = init_tmp_db();
    $t = $db->start_transaction();

    $q = $t->prepare("SELECT I, C FROM TEST1 WHERE I = 1 FOR UPDATE");
    var_dump($q->name);
    $q->set_name("my_cursor");
    var_dump($q->name);
    $q->execute($t);
    var_dump($q->fetch_row()[0]);

    $t->execute("UPDATE TEST1 SET C = 'current' WHERE CURRENT OF my_cursor");
    $q->close_cursor();
    var_dump($t->query("SELECT C FROM TEST1 WHERE I = 1")->fetch_row()[0]);

    // On an already open cursor
    $q2 = $t->query("SELECT I, C FROM TEST1 WHERE I = 1 FOR UPDATE");
    $q2->set_name("open_cursor");
    var_dump($q2->name);
    var_dump($q2->fetch_row()[0]);
    $t->execute("UPDATE TEST1 SET C = 'open' WHERE CURRENT OF open_cursor");
    $q2->close_cursor();
    var_dump($t->query("SELECT C FROM TEST1 WHERE I = 1")->fetch_row()[0]);

    $q->free();
    try {
        $q->set_name("x");
    } catch (\FireBird\Fb_Exception $e) {
        var_dump(get_class($e));
    }

    $t->rollback();
})();

?>
--EXPECT--
string(0) ""
string(9) "my_cursor"
int(1)
string(7) "current"
string(11) "open_cursor"
int(1)
string(4) "open"
string(27) "FireBird\Fb_Logic_Exception"
