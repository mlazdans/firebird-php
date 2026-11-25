--TEST--
FireBird: out-of-range integer arguments throw Fb_Value_Exception
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

use const FireBird\BLOB_SEEK_START;
use const FireBird\BLOB_SEEK_END;

require_once('functions.inc');

function try_call(string $label, callable $f): void
{
    try {
        $f();
        echo "$label: OK\n";
    } catch (\Throwable $e) {
        echo "$label: " . get_class($e) . ": " . $e->getMessage() . "\n";
    }
}

(function(){
    $db = init_tmp_db();
    $t = $db->start_transaction();

    echo "-- Transaction_Builder::wait\n";
    foreach ([-2, -1, 0, 0x7FFF, 0x8000, PHP_INT_MAX] as $v) {
        try_call("wait($v)", fn() => (new \FireBird\Transaction_Builder)->wait($v));
    }

    echo "-- Database::get_limbo_transactions\n";
    foreach ([0, 1, 0x7FFF, 0x8000, -1] as $v) {
        try_call("get_limbo_transactions($v)", fn() => $db->get_limbo_transactions($v));
    }

    echo "-- Blob::seek\n";
    $b = $t->create_blob();
    try_call("seek(0, -1)", fn() => $b->seek(0, -1));
    try_call("seek(0, 3)", fn() => $b->seek(0, 3));
    try_call("seek(2**31, START)", fn() => $b->seek(2**31, BLOB_SEEK_START));
    try_call("seek(-2**31 - 1, END)", fn() => $b->seek(-2**31 - 1, BLOB_SEEK_END));
    try_call("seek(PHP_INT_MAX, START)", fn() => $b->seek(PHP_INT_MAX, BLOB_SEEK_START));
    $b->cancel();

    $t->rollback();
})();

?>
--EXPECT--
-- Transaction_Builder::wait
wait(-2): FireBird\Fb_Value_Exception: lock_timeout argument must be between -1 and 32767
wait(-1): OK
wait(0): OK
wait(32767): OK
wait(32768): FireBird\Fb_Value_Exception: lock_timeout argument must be between -1 and 32767
wait(9223372036854775807): FireBird\Fb_Value_Exception: lock_timeout argument must be between -1 and 32767
-- Database::get_limbo_transactions
get_limbo_transactions(0): FireBird\Fb_Value_Exception: Invalid max_count argument. Valid range 1 - 32767
get_limbo_transactions(1): OK
get_limbo_transactions(32767): OK
get_limbo_transactions(32768): FireBird\Fb_Value_Exception: Invalid max_count argument. Valid range 1 - 32767
get_limbo_transactions(-1): FireBird\Fb_Value_Exception: Invalid max_count argument. Valid range 1 - 32767
-- Blob::seek
seek(0, -1): FireBird\Fb_Value_Exception: Invalid mode argument. Use one of BLOB_SEEK_* constants
seek(0, 3): FireBird\Fb_Value_Exception: Invalid mode argument. Use one of BLOB_SEEK_* constants
seek(2**31, START): FireBird\Fb_Value_Exception: offset argument must be between -2147483648 and 2147483647
seek(-2**31 - 1, END): FireBird\Fb_Value_Exception: offset argument must be between -2147483648 and 2147483647
seek(PHP_INT_MAX, START): FireBird\Fb_Value_Exception: offset argument must be between -2147483648 and 2147483647
