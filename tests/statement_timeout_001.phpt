--TEST--
Statement::set_timeout()
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

(function(){
    $db = init_tmp_db();
    $t = $db->start_transaction();
    $t->execute("UPDATE TEST1 SET C = 'locked' WHERE I = 1");

    $args = new \FireBird\Connect_Args;
    args_apply_defaults($args);
    $args->database = $db->args->database;
    $db2 = \FireBird\Database::connect($args);

    // Waits for $t's lock. The lock timeout ends the wait if the statement timeout does not.
    $t2 = $db2->start_transaction((new \FireBird\Transaction_Builder)->isolation_snapshot()->wait(5));
    $q = $t2->prepare("UPDATE TEST1 SET C = 'waiting' WHERE I = 1");
    var_dump($q->get_timeout());
    $q->set_timeout(100);
    var_dump($q->get_timeout());
    try {
        $q->execute($t2);
    } catch (\FireBird\Fb_Server_Exception $e) {
        var_dump($e->getCode(), $e->getMessage());
    }

    // Other statements are not limited
    var_dump($t2->query("SELECT COUNT(*) FROM TEST1")->fetch_row()[0] > 0);

    try {
        $q->set_timeout(-1);
    } catch (\FireBird\Fb_Value_Exception $e) {
        var_dump($e->getMessage());
    }

    $q->free();
    try {
        $q->set_timeout(1);
    } catch (\FireBird\Fb_Exception $e) {
        var_dump(get_class($e));
    }

    $t2->rollback();
    $db2->disconnect();
    $t->rollback();
})();

?>
--EXPECT--
int(0)
int(100)
int(335544794)
string(56) "operation was cancelled
Statement level timeout expired."
bool(true)
string(85) "FireBird\Statement::set_timeout(): Argument #1 ($ms) must be between 0 and 4294967295"
string(27) "FireBird\Fb_Logic_Exception"
