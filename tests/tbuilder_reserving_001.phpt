--TEST--
FireBird: Transaction_Builder::reserving_table() lock compatibility
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);
namespace FireBirdTests;
require_once('functions.inc');

use FireBird\Table_Reserve_Mode;
use FireBird\Transaction_Builder as TB;

$db = init_tmp_db(init_default_tables: false);
$t = $db->start_transaction();
$t->execute("CREATE TABLE R1 (I INTEGER)");
$t->execute("CREATE TABLE R2 (I INTEGER)");
$t->commit();

$modes = [
    'SHARED_READ' => Table_Reserve_Mode::SharedRead,
    'SHARED_WRITE' => Table_Reserve_Mode::SharedWrite,
    'PROTECTED_READ' => Table_Reserve_Mode::ProtectedRead,
    'PROTECTED_WRITE' => Table_Reserve_Mode::ProtectedWrite,
];

echo "compatibility\n";
foreach ($modes as $n1 => $m1) {
    $line = [];
    foreach ($modes as $n2 => $m2) {
        $t1 = $db->start_transaction((new TB)->reserving_table("R1", $m1));
        try {
            $t2 = $db->start_transaction((new TB)->wait(0)->reserving_table("R1", $m2));
            $t2->commit();
            $line[] = "Yes";
        } catch (\FireBird\Fb_Server_Exception $e) {
            $line[] = "No";
        }
        $t1->commit();
    }
    printf("%-15s %s\n", $n1, implode(" ", $line));
}

echo "other tables not affected\n";
$t1 = $db->start_transaction((new TB)->reserving_table("R1", Table_Reserve_Mode::ProtectedWrite));
$t2 = $db->start_transaction((new TB)->wait(0));
try {
    $t2->execute("INSERT INTO R1 VALUES (1)");
    echo "R1 write ok?!\n";
} catch (\FireBird\Fb_Server_Exception $e) {
    echo "R1 write: ", $e->getMessage(), "\n";
}
$t2->execute("INSERT INTO R2 VALUES (1)");
echo "R2 write ok\n";
$t2->rollback();
$t1->commit();

echo "latest wins\n";
$b = (new TB)->reserving_table("R1", Table_Reserve_Mode::ProtectedWrite)->reserving_table("R2")->reserving_table("R1", Table_Reserve_Mode::SharedRead);
$b->dump_state();
$t1 = $db->start_transaction($b);
$t2 = $db->start_transaction((new TB)->wait(0)->reserving_table("R1", Table_Reserve_Mode::ProtectedWrite));
echo "R1 protected write in t2 ok\n";
$t2->commit();
$t1->commit();

echo "done\n";
?>
--EXPECTF--
compatibility
SHARED_READ     Yes Yes Yes Yes
SHARED_WRITE    Yes Yes No No
PROTECTED_READ  Yes No Yes No
PROTECTED_WRITE Yes No No No
other tables not affected
R1 write: lock conflict on no wait transaction
Acquire lock for relation (R1) failed
R2 write ok
latest wins
Transaction_Builder::dump_state
  read_only: 0
  ignore_limbo: 0
  auto_commit: 0
  no_auto_undo: 0
  isolation_mode: 1
  lock_timeout: -1
  snapshot_at_number: 0
  reserving: R1 0
  reserving: R2 0
R1 protected write in t2 ok
done
