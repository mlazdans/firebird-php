--TEST--
FireBird: Dtc misuse errors and refused transaction control SQL
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);
namespace FireBirdTests;
require_once('functions.inc');

function try_(string $label, callable $f): void {
    try {
        $f();
        echo "$label: ok\n";
    } catch (\Throwable $e) {
        echo "$label: ", get_class($e), ": ", $e->getMessage(), "\n";
    }
}

$db1 = init_tmp_db(init_default_tables: false);
$db2 = init_tmp_db(init_default_tables: false);
foreach ([$db1, $db2] as $db) {
    $t = $db->start_transaction();
    $t->execute("CREATE TABLE DT (I INTEGER)");
    $t->commit();
}

$dtc = new \FireBird\Dtc();
$t1 = $dtc->new_transaction($db1);
$t2 = $dtc->new_transaction($db2);

try_("same connection twice", fn() => $dtc->new_transaction($db1));
try_("start empty", fn() => (new \FireBird\Dtc)->start());
try_("commit not started", fn() => $dtc->commit());
try_("new Distributed_Transaction", fn() => new \FireBird\Distributed_Transaction());
try_("new Statementable", fn() => new \FireBird\Statementable());
try_("commit on member", fn() => $t1->commit());
try_("wrong type", fn() => $db1->prepare(new \stdClass, "SELECT 1 FROM RDB\$DATABASE"));

$dtc->start();
try_("new_transaction after start", fn() => $dtc->new_transaction($db1));
try_("start twice", fn() => $dtc->start());
try_("disconnect while active", fn() => $db1->disconnect());

$t1->execute("INSERT INTO DT VALUES (1)");
$t2->execute("INSERT INTO DT VALUES (1)");
foreach (["COMMIT", "ROLLBACK", "COMMIT RETAIN", "ROLLBACK RETAIN", "SET TRANSACTION"] as $sql) {
    try_("execute $sql", fn() => $t1->execute($sql));
    try_("query $sql", fn() => $t2->query($sql));
}
try_("execute SELECT", fn() => $t1->execute("SELECT 1 FROM RDB\$DATABASE"));
try_("execute EXECUTE BLOCK", fn() => $t1->execute("EXECUTE BLOCK AS BEGIN END"));
$dtc->commit();

foreach ([$db1, $db2] as $db) {
    $t = $db->start_transaction();
    var_dump($t->query("SELECT COUNT(*) AS C FROM DT")->fetch_object()->C);
    $t->commit();
}
?>
--EXPECT--
same connection twice: FireBird\Fb_Logic_Exception: Database already has a transaction in this Dtc
start empty: FireBird\Fb_Logic_Exception: Nothing to start: create transactions with Dtc::new_transaction() first
commit not started: FireBird\Fb_Logic_Exception: invalid transaction handle (expecting explicit transaction start)
new Distributed_Transaction: Error: Call to private FireBird\Distributed_Transaction::__construct() from global scope
new Statementable: Error: Cannot instantiate abstract class FireBird\Statementable
commit on member: Error: Call to undefined method FireBird\Distributed_Transaction::commit()
wrong type: TypeError: FireBird\Database::prepare(): Argument #1 ($tr) must be of type FireBird\Statementable, stdClass given
new_transaction after start: FireBird\Fb_Logic_Exception: Distributed transaction already started
start twice: FireBird\Fb_Logic_Exception: Distributed transaction already started
disconnect while active: FireBird\Fb_Logic_Exception: Cannot disconnect with 1 active transaction(s): commit or roll back first
execute COMMIT: FireBird\Fb_Logic_Exception: SET TRANSACTION, COMMIT and ROLLBACK are not allowed in a distributed transaction: use Dtc methods
query COMMIT: FireBird\Fb_Logic_Exception: SET TRANSACTION, COMMIT and ROLLBACK are not allowed in a distributed transaction: use Dtc methods
execute ROLLBACK: FireBird\Fb_Logic_Exception: SET TRANSACTION, COMMIT and ROLLBACK are not allowed in a distributed transaction: use Dtc methods
query ROLLBACK: FireBird\Fb_Logic_Exception: SET TRANSACTION, COMMIT and ROLLBACK are not allowed in a distributed transaction: use Dtc methods
execute COMMIT RETAIN: FireBird\Fb_Logic_Exception: SET TRANSACTION, COMMIT and ROLLBACK are not allowed in a distributed transaction: use Dtc methods
query COMMIT RETAIN: FireBird\Fb_Logic_Exception: SET TRANSACTION, COMMIT and ROLLBACK are not allowed in a distributed transaction: use Dtc methods
execute ROLLBACK RETAIN: FireBird\Fb_Logic_Exception: SET TRANSACTION, COMMIT and ROLLBACK are not allowed in a distributed transaction: use Dtc methods
query ROLLBACK RETAIN: FireBird\Fb_Logic_Exception: SET TRANSACTION, COMMIT and ROLLBACK are not allowed in a distributed transaction: use Dtc methods
execute SET TRANSACTION: FireBird\Fb_Logic_Exception: SET TRANSACTION, COMMIT and ROLLBACK are not allowed in a distributed transaction: use Dtc methods
query SET TRANSACTION: FireBird\Fb_Logic_Exception: SET TRANSACTION, COMMIT and ROLLBACK are not allowed in a distributed transaction: use Dtc methods
execute SELECT: ok
execute EXECUTE BLOCK: ok
int(1)
int(1)
