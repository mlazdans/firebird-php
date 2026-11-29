--TEST--
FireBird: Dtc freed while active rolls back, freed while prepared stays in limbo
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);
namespace FireBirdTests;
require_once('functions.inc');

function count_rows(\FireBird\Database $db): int {
    $t = $db->start_transaction();
    $c = $t->query("SELECT COUNT(*) AS C FROM DT")->fetch_object()->C;
    $t->commit();
    return $c;
}

$db1 = init_tmp_db(init_default_tables: false);
$db2 = init_tmp_db(init_default_tables: false);
foreach ([$db1, $db2] as $db) {
    $t = $db->start_transaction();
    $t->execute("CREATE TABLE DT (I INTEGER)");
    $t->commit();
}

echo "freed while active\n";
$dtc = new \FireBird\Dtc();
$a = $dtc->new_transaction($db1);
$b = $dtc->new_transaction($db2);
$dtc->start();
$a->execute("INSERT INTO DT VALUES (1)");
$b->execute("INSERT INTO DT VALUES (1)");
unset($dtc, $a, $b);
var_dump(count_rows($db1), count_rows($db2));

echo "freed while prepared\n";
$dtc = new \FireBird\Dtc();
$a = $dtc->new_transaction($db1);
$b = $dtc->new_transaction($db2);
$dtc->start();
$ids = [$a->get_info()->id, $b->get_info()->id];
$a->execute("INSERT INTO DT VALUES (2)");
$b->execute("INSERT INTO DT VALUES (2)");
$dtc->prepare_2pc();
unset($dtc, $a, $b);

foreach ([$db1, $db2] as $i => $db) {
    // Limbo, with the participants recorded for gfix
    $t = $db->start_transaction();
    $r = $t->query("SELECT RDB\$TRANSACTION_STATE AS S, OCTET_LENGTH(RDB\$TRANSACTION_DESCRIPTION) AS L
        FROM RDB\$TRANSACTIONS WHERE RDB\$TRANSACTION_ID = ?", $ids[$i])->fetch_object();
    var_dump($r->S, $r->L > 0);
    $t->commit();
    $db->reconnect_transaction($ids[$i])->commit();
}
var_dump(count_rows($db1), count_rows($db2));
?>
--EXPECT--
freed while active
int(0)
int(0)
freed while prepared
int(1)
bool(true)
int(1)
bool(true)
int(1)
int(1)
