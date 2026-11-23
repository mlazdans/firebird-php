--TEST--
FireBird: transactions
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

(function(){
    $t = init_tmp_db(init_default_tables:false)->new_transaction();

    $table = "TEST_001";

    $queries = [
        "SET TRANSACTION",
        empty($db_file) ? load_file_or_die(Config::$pwd."/001-TEST_001.sql") : 'SELECT * FROM RDB$DATABASE',
        "COMMIT RETAIN",
        "DELETE FROM $table",
        "COMMIT RETAIN",
        "INSERT INTO $table (BLOB_1) VALUES ('This should be inserted')",
        "SAVEPOINT sp_name",
        "INSERT INTO $table (BLOB_1) VALUES ('This should be deleted')",
        "ROLLBACK TO SAVEPOINT sp_name",
        "COMMIT",
    ];

    execute_immediate_bulk($t, $queries);

    $t->execute("SET TRANSACTION");
    $q = $t->query("SELECT BLOB_1 FROM $table")->set_fetch_flags(\FireBird\FETCH_BLOB_TEXT);
    fetch_and_print($q);
    $t->execute("COMMIT");
})();

?>
--EXPECT--
object(stdClass) {
  ["BLOB_1"]=>
  string(23) "This should be inserted"
}