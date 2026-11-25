--TEST--
FireBird: Transaction_Builder::reserving_table() errors, clone, Dtc
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);
namespace FireBirdTests;
require_once('functions.inc');
use FireBird\Transaction_Builder as TB;

$db = init_tmp_db(init_default_tables: false);
$t = $db->start_transaction();
$t->execute("CREATE TABLE R1 (I INTEGER)");
$t->execute("CREATE TABLE R2 (I INTEGER)");
$t->commit();

echo "argument errors\n";
try { (new TB)->reserving_table(""); } catch (\ValueError $e) { echo $e->getMessage(), "\n"; }
try { (new TB)->reserving_table("R1", -1); } catch (\ValueError $e) { echo $e->getMessage(), "\n"; }
try { (new TB)->reserving_table("R1", 4); } catch (\ValueError $e) { echo $e->getMessage(), "\n"; }

echo "name is not uppercased\n";
try {
    $db->start_transaction((new TB)->reserving_table("r1"));
} catch (\FireBird\Fb_Server_Exception $e) {
    echo $e->getMessage(), "\n";
}

echo "unknown table\n";
try {
    $db->start_transaction((new TB)->reserving_table("NO_SUCH_TABLE", TB::SHARED_WRITE));
} catch (\FireBird\Fb_Server_Exception $e) {
    echo $e->getMessage(), "\n";
}

echo "write reservation in read only transaction\n";
try {
    $db->start_transaction((new TB)->read_only()->reserving_table("R1", TB::SHARED_WRITE));
} catch (\FireBird\Fb_Server_Exception $e) {
    echo $e->getMessage(), "\n";
}

echo "clone is independent\n";
$a = (new TB)->ignore_limbo()->wait(5)->reserving_table("R1", TB::SHARED_WRITE);
$c = clone $a;
$a->reserving_table("R2")->reserving_table("R1", TB::PROTECTED_READ);
unset($a);
$c->dump_state();
$t1 = $db->start_transaction($c);
$t1->commit();

echo "Dtc keeps its own copy\n";
$db2 = init_tmp_db(init_default_tables: false);
$b = (new TB)->reserving_table("R1", TB::PROTECTED_WRITE);
$dtc = new \FireBird\Dtc();
$x = $dtc->new_transaction($db, $b);
$y = $dtc->new_transaction($db2);
$b->reserving_table("R1", TB::SHARED_READ);
unset($b);
$dtc->start();
$t2 = $db->start_transaction((new TB)->wait(0));
try {
    $t2->execute("INSERT INTO R1 VALUES (1)");
    echo "R1 write ok?!\n";
} catch (\FireBird\Fb_Server_Exception $e) {
    echo "R1 write: ", $e->getMessage(), "\n";
}
$t2->rollback();
$dtc->commit();

echo "done\n";
?>
--EXPECTF--
argument errors
FireBird\Transaction_Builder::reserving_table(): Argument #1 ($table) cannot be empty
FireBird\Transaction_Builder::reserving_table(): Argument #2 ($mode) must be one of Transaction_Builder::SHARED_READ, PROTECTED_READ, SHARED_WRITE or PROTECTED_WRITE
FireBird\Transaction_Builder::reserving_table(): Argument #2 ($mode) must be one of Transaction_Builder::SHARED_READ, PROTECTED_READ, SHARED_WRITE or PROTECTED_WRITE
name is not uppercased
invalid parameter in transaction parameter block
Table or view r1 not defined in system tables after table reservation isc_tpb_lock_read in TPB
unknown table
invalid parameter in transaction parameter block
Table or view NO_SUCH_TABLE not defined in system tables after table reservation isc_tpb_lock_write in TPB
write reservation in read only transaction
invalid parameter in transaction parameter block
Cannot take a table reservation isc_tpb_lock_write in TPB because the transaction is in read only mode
clone is independent
Transaction_Builder::dump_state
  read_only: 0
  ignore_limbo: 1
  auto_commit: 0
  no_auto_undo: 0
  isolation_mode: 1
  lock_timeout: 5
  snapshot_at_number: 0
  reserving: R1 2
Dtc keeps its own copy
R1 write: lock conflict on no wait transaction
Acquire lock for relation (R1) failed
done
