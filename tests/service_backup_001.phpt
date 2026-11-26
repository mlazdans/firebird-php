--TEST--
Service::backup() / restore(): streamed round trip, progress, errors disconnect
--SKIPIF--
<?php
include("skipif.inc");
require_once("config.inc");
if (empty(\FireBirdTests\Config::$host)) print "skip service tests need a remote connection";
?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

function svc(): \FireBird\Service {
    $a = new \FireBird\Service_Connect_Args;
    $a->service_name = Config::$host . ":service_mgr";
    $a->user_name = Config::$user_name;
    $a->password = Config::$password;
    return \FireBird\Service::connect($a);
}

function count_rows(string $path): int {
    $a = new \FireBird\Connect_Args;
    $a->database = Config::$host . ":$path";
    args_apply_defaults($a);
    $db = \FireBird\Database::connect($a);
    $n = $db->start_transaction()->query("SELECT COUNT(*) FROM T")->fetch_row()[0];
    $db->disconnect();
    return $n;
}

function try_restore($stream, string $dst, int $options, ?callable $progress = null): void {
    $svc = svc();
    try {
        $svc->restore($stream, $dst, $options, $progress);
        print "no error\n";
    } catch (\Throwable $e) {
        print get_class($e) . "\n";
    }
    try {
        $svc->get_server_info();
    } catch (\FireBird\Fb_Logic_Exception $e) {
        print $e->getMessage() . "\n";
    }
}

(function(){
    $db = init_tmp_db("", true, false);
    $t = $db->start_transaction();
    $t->execute("CREATE TABLE T (ID INTEGER, S VARCHAR(50))");
    $t->commit_ret();
    $t->execute("EXECUTE BLOCK AS DECLARE I INT = 0; BEGIN WHILE (I < 1000) DO BEGIN INSERT INTO T VALUES (:I, 'row'); I = I + 1; END END");
    $t->commit();

    $src = substr($db->args->database, strlen(Config::$host) + 1);
    $dst = "$src.restored.fdb";

    print "--- backup to a stream\n";
    $bk = fopen('php://temp', 'w+');
    svc()->backup($src, $bk, \FireBird\Service::BKP_ZIP);
    var_dump(ftell($bk) > 0);

    print "--- restore from the stream, with progress\n";
    rewind($bk);
    $lines = [];
    svc()->restore($bk, $dst, 0, function(string $l) use (&$lines) { $lines[] = $l; });
    var_dump(count($lines) > 0, str_starts_with($lines[0], "gbak:"), count_rows($dst));

    print "--- restore onto an existing database (default create)\n";
    rewind($bk);
    try_restore($bk, $dst, 0);

    print "--- garbage input\n";
    $g = fopen('php://temp', 'w+');
    fwrite($g, str_repeat("garbage!", 1000));
    rewind($g);
    try_restore($g, $dst, \FireBird\Service::RES_REPLACE);

    print "--- truncated input\n";
    rewind($bk);
    $tr = fopen('php://temp', 'w+');
    fwrite($tr, fread($bk, 1000));
    rewind($tr);
    try_restore($tr, $dst, \FireBird\Service::RES_REPLACE);

    print "--- progress throws\n";
    rewind($bk);
    try_restore($bk, $dst, \FireBird\Service::RES_REPLACE, function(string $l) { throw new \RuntimeException("stop"); });

    print "--- backup to a read-only stream\n";
    $svc = svc();
    try {
        $svc->backup($src, fopen('php://memory', 'r'));
    } catch (\FireBird\Fb_Exception $e) {
        print $e->getMessage() . "\n";
    }

    print "--- replace works after the failures\n";
    rewind($bk);
    svc()->restore($bk, $dst, \FireBird\Service::RES_REPLACE);
    var_dump(count_rows($dst));

    $a = new \FireBird\Connect_Args;
    $a->database = Config::$host . ":$dst";
    args_apply_defaults($a);
    \FireBird\Database::connect($a)->drop();
})();
?>
--EXPECT--
--- backup to a stream
bool(true)
--- restore from the stream, with progress
bool(true)
bool(true)
int(1000)
--- restore onto an existing database (default create)
FireBird\Fb_Server_Exception
Service is not connected
--- garbage input
FireBird\Fb_Server_Exception
Service is not connected
--- truncated input
FireBird\Fb_Server_Exception
Service is not connected
--- progress throws
RuntimeException
Service is not connected
--- backup to a read-only stream
Could not write backup data to stream
--- replace works after the failures
int(1000)
