--TEST--
Batch: blobs of a failed add_array() stay in the batch and can overflow it
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

function counters(string $call, \FireBird\Batch $b): void
{
    printf("%-23s pending_bytes=%-2d blob_count=%-4d blob_bytes=%d\n",
        $call, $b->pending_bytes, $b->blob_count, $b->blob_bytes);
}

function exception_name(\Throwable $e): string
{
    return substr(strrchr(get_class($e), "\\"), 1) . ": " . str_replace("\n", "; ", $e->getMessage());
}

(function(){
    $t = init_tmp_db()->start_transaction();
    $t->execute("CREATE TABLE BT (ID INTEGER, B BLOB SUB_TYPE TEXT)");
    $t->commit_ret();

    $args = new \FireBird\Batch_Args;
    $args->buffer_bytes_size = 1048576;
    echo "buffer_bytes_size=1048576\n";
    $b = $t->prepare("INSERT INTO BT (ID, B) VALUES (?, ?)")->create_batch($args);

    // 599 good rows with a 1000-byte blob each, then a row that fails to bind
    $rows = [];
    for ($i = 1; $i < 600; $i++) {
        $rows[] = [$i, str_repeat("z", 1000)];
    }
    $rows[] = [[], str_repeat("z", 1000)];

    // No rows are added, but the 599 blobs bound before the bad row stay
    for ($k = 1; $k <= 2; $k++) {
        try {
            $b->add_array($rows);
        } catch (\FireBird\Fb_Value_Exception $e) {
            printf("%-23s %s\n", "add_array(600 rows) #$k", exception_name($e));
        }
        counters("", $b);
    }

    // Leftover blobs exceed the 1 MB blob buffer: the good row's blob is lost
    $b->add(1000, "small");
    counters('add(1000, "small")', $b);
    try {
        $b->execute($t);
    } catch (\FireBird\Fb_Server_Exception $e) {
        printf("%-23s %s\n", "execute()", exception_name($e));
    }

    // Firebird keeps the batch filled after this error: the next execute fails the same way
    $b->add(1001, "small");
    try {
        $b->execute($t);
    } catch (\FireBird\Fb_Server_Exception $e) {
        printf("%-23s %s\n", 'add(1001) + execute()', exception_name($e));
    }

    // cancel() empties it
    $b->cancel();
    counters("cancel()", $b);
    $b->add(1002, "small");
    printf("%-23s %d rows\n", 'add(1002) + execute()', count($b->execute($t)->counts));

    $q = $t->query("SELECT ID, B FROM BT")->set_fetch_flags(\FireBird\FETCH_BLOB_TEXT);
    while ($r = $q->fetch_row()) {
        printf("%-23s ID=%d B=%s\n", "table", $r[0], $r[1]);
    }

    $t->rollback();
})();

?>
--EXPECTF--
buffer_bytes_size=1048576
add_array(600 rows) #1  Fb_Value_Exception: Row 599: Argument 1: type mismatch 'array' to SQL type 'INTEGER'
                        pending_bytes=0  blob_count=599  blob_bytes=608584
add_array(600 rows) #2  Fb_Value_Exception: Row 599: Argument 1: type mismatch 'array' to SQL type 'INTEGER'
                        pending_bytes=0  blob_count=1198 blob_bytes=1217168
add(1000, "small")      pending_bytes=20 blob_count=1199 blob_bytes=1217192
execute()               Fb_Server_Exception: Dynamic SQL Error; SQL error code = -104; Unknown blob ID %s in the batch message
add(1001) + execute()   Fb_Server_Exception: Dynamic SQL Error; SQL error code = -104; Unknown blob ID %s in the batch message
cancel()                pending_bytes=0  blob_count=0    blob_bytes=0
add(1002) + execute()   1 rows
table                   ID=1002 B=small