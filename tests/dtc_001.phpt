--TEST--
FireBird: Dtc commit, rollback, retaining, prepare_2pc across two databases
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);
namespace FireBirdTests;
require_once('functions.inc');

function rows(\FireBird\Database $db): string {
    $t = $db->start_transaction();
    $r = $t->query("SELECT CAST(LIST(I, ',') AS VARCHAR(1000)) AS L FROM (SELECT I FROM DT ORDER BY I)")->fetch_object();
    $t->commit();
    return (string)$r->L;
}

$db1 = init_tmp_db(init_default_tables: false);
$db2 = init_tmp_db(init_default_tables: false);
foreach ([$db1, $db2] as $db) {
    $t = $db->start_transaction();
    $t->execute("CREATE TABLE DT (I INTEGER, B BLOB SUB_TYPE TEXT)");
    $t->commit();
}

$dtc = new \FireBird\Dtc();
$t1 = $dtc->new_transaction($db1);
$t2 = $dtc->new_transaction($db2, (new \FireBird\Transaction_Builder)->read_only(false));
var_dump($t1 instanceof \FireBird\Statementable, $t1->database === $db1, $t2->database === $db2);

echo "commit\n";
$dtc->start();
var_dump($t1->get_info()->id > 0, $t2->get_info()->id > 0);
$t1->execute("INSERT INTO DT (I) VALUES (1)");
$t2->query("INSERT INTO DT (I) VALUES (?)", 1);
$db1->prepare($t1, "INSERT INTO DT (I) VALUES (?)")->execute($t1, 2);
$blob = $t2->create_blob();
$blob->put("hello");
$blob->close();
$t2->query("INSERT INTO DT (I, B) VALUES (2, ?)", $blob->id());
var_dump($blob->transaction === $t2);
$dtc->commit();
echo rows($db1), " | ", rows($db2), "\n";

echo "commit_ret, rollback\n";
$dtc->start();
$t1->execute("INSERT INTO DT (I) VALUES (3)");
$dtc->commit_ret();
$t2->execute("INSERT INTO DT (I) VALUES (3)");
$dtc->rollback();
echo rows($db1), " | ", rows($db2), "\n";

echo "rollback_ret, commit\n";
$dtc->start();
$t1->execute("INSERT INTO DT (I) VALUES (4)");
$dtc->rollback_ret();
$t2->execute("INSERT INTO DT (I) VALUES (4)");
$dtc->commit();
echo rows($db1), " | ", rows($db2), "\n";

echo "prepare_2pc, commit\n";
$dtc->start();
$t1->execute("INSERT INTO DT (I) VALUES (5)");
$t2->execute("INSERT INTO DT (I) VALUES (5)");
$dtc->prepare_2pc();
$dtc->commit();
echo rows($db1), " | ", rows($db2), "\n";

echo "blob read back\n";
$dtc->start();
$r = $t2->query("SELECT B FROM DT WHERE I = 2")->fetch_object();
$b = $t2->open_blob($r->B);
var_dump($b->get());
$b->close();
$dtc->rollback();
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
commit
bool(true)
bool(true)
bool(true)
1,2 | 1,2
commit_ret, rollback
1,2,3 | 1,2
rollback_ret, commit
1,2,3 | 1,2,4
prepare_2pc, commit
1,2,3,5 | 1,2,4,5
blob read back
string(5) "hello"
