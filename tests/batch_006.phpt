--TEST--
Batch: pending_bytes, total_bytes, blob_count, blob_bytes and the buffer limit
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

function counters(string $call, \FireBird\Batch $b): void
{
    printf("%-21s pending_bytes=%-3d total_bytes=%-3d blob_count=%d blob_bytes=%d\n",
        $call, $b->pending_bytes, $b->total_bytes, $b->blob_count, $b->blob_bytes);
}

function exception_name(\Throwable $e): string
{
    return substr(strrchr(get_class($e), "\\"), 1) . ": " . str_replace("\n", "; ", $e->getMessage());
}

(function(){
    $t = init_tmp_db()->start_transaction();
    // A row is 20 bytes: INTEGER, BLOB ID and their NULL flags, aligned
    $t->execute("CREATE TABLE BT (ID INTEGER, B BLOB SUB_TYPE TEXT)");
    $t->commit_ret();
    $sql = "INSERT INTO BT (ID, B) VALUES (?, ?)";

    $b = $t->prepare($sql)->create_batch();
    counters("new batch", $b);

    $b->add(1, null);
    counters("add(1, null)", $b);

    // A blob takes a 16-byte header + data, padded to 4: 16 + 5 -> 24
    $b->add(2, "hello");
    counters('add(2, "hello")', $b);

    // 16 + 1 -> 20
    $b->add_array([[3, "x"], [4, null]]);
    counters("add_array(2 rows)", $b);

    // Adds nothing: neither the rows nor the blob of the row before the bad one
    try {
        $b->add_array([[5, "yy"], [[], null]]);
    } catch (\FireBird\Fb_Value_Exception $e) {
        printf("%-21s %s\n", "add_array(bad row 2)", exception_name($e));
    }
    counters("", $b);

    printf("%-21s %d rows\n", "execute()", count($b->execute($t)->counts));
    counters("", $b);

    $b->add(6, "abc");
    $b->cancel();
    counters("add + cancel()", $b);

    $b->free();
    try {
        $b->pending_bytes;
    } catch (\FireBird\Fb_Logic_Exception $e) {
        printf("%-21s %s\n", "read after free()", exception_name($e));
    }

    // 1048576 / 20 = 52428 rows, 1048576 / (16 + 1000) = 1032 blobs
    $args = new \FireBird\Batch_Args;
    $args->buffer_bytes_size = 1048576;
    echo "buffer_bytes_size=1048576\n";

    $blob = str_repeat("z", 1000);
    $cases = [
        ["rows", 52428, null],
        ["rows", 52429, null],
        ["blobs", 1032, $blob],
        ["blobs", 1033, $blob],
    ];
    foreach ($cases as [$what, $n, $value]) {
        $b = $t->prepare($sql)->create_batch($args);
        $b->add_array(array_fill(0, $n, [1, $value]));
        $bytes = $what == "rows" ? "pending_bytes=$b->pending_bytes" : "blob_bytes=$b->blob_bytes";
        try {
            $b->execute($t);
            $result = "executed";
        } catch (\FireBird\Fb_Exception $e) {
            $result = exception_name($e);
        }
        printf("%-21s %s: %s\n", "add_array($n $what)", $bytes, $result);

        // Empty after execute(), also after a refused one
        $b->add(2, $value);
        printf("%-21s %d rows\n", "add + execute()", count($b->execute($t)->counts));
        $b->free();
    }

    $t->rollback();
})();

?>
--EXPECTF--
new batch             pending_bytes=0   total_bytes=0   blob_count=0 blob_bytes=0
add(1, null)          pending_bytes=20  total_bytes=20  blob_count=0 blob_bytes=0
add(2, "hello")       pending_bytes=40  total_bytes=40  blob_count=1 blob_bytes=24
add_array(2 rows)     pending_bytes=80  total_bytes=80  blob_count=2 blob_bytes=44
add_array(bad row 2)  Fb_Value_Exception: Row 1: Argument 1: type mismatch 'array' to SQL type 'INTEGER'
                      pending_bytes=80  total_bytes=80  blob_count=2 blob_bytes=44
execute()             4 rows
                      pending_bytes=0   total_bytes=80  blob_count=0 blob_bytes=0
add + cancel()        pending_bytes=0   total_bytes=100 blob_count=0 blob_bytes=0
read after free()     Fb_Logic_Exception: Batch has been freed
buffer_bytes_size=1048576
add_array(52428 rows) pending_bytes=1048560: executed
add + execute()       1 rows
add_array(52429 rows) pending_bytes=1048580: Fb_Server_Exception: Internal buffer overflow - batch too big
add + execute()       1 rows
add_array(1032 blobs) blob_bytes=1048512: executed
add + execute()       1 rows
add_array(1033 blobs) blob_bytes=1049528: Fb_Server_Exception: Dynamic SQL Error; SQL error code = -104; Unknown blob ID %s in the batch message
add + execute()       1 rows