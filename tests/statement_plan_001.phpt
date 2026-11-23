--TEST--
Statement::get_plan()
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

(function(){
    $t = init_tmp_db()->start_transaction();

    $q = $t->prepare("SELECT * FROM TEST1");
    var_dump(str_starts_with($q->get_plan(), "Select Expression"));
    var_dump(str_starts_with($q->get_plan(false), "PLAN"));

    // Same after execute
    $q->execute($t);
    var_dump(str_starts_with($q->get_plan(false), "PLAN"));

    $q = $t->query("SELECT * FROM TEST1");
    var_dump(str_starts_with($q->get_plan(), "Select Expression"));
    var_dump(str_starts_with($q->get_plan(false), "PLAN"));

    $q = $t->prepare("INSERT INTO TEST1 (I, C) VALUES (1, 'a')");
    var_dump($q->get_plan(), $q->get_plan(false));

    $q = $t->prepare("SELECT * FROM TEST1");
    $q->free();
    try {
        $q->get_plan();
    } catch (\FireBird\Fb_Exception $e) {
        var_dump(get_class($e));
    }

    $t->rollback();
})();

?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
string(0) ""
string(0) ""
string(27) "FireBird\Fb_Logic_Exception"
