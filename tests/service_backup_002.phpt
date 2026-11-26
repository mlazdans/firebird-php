--TEST--
Service::backup_on_server() / restore_on_server(): round trip with progress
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

(function(){
    $db = init_tmp_db("", true, false);
    $t = $db->start_transaction();
    $t->execute("CREATE TABLE T (ID INTEGER)");
    $t->commit_ret();
    $t->execute("EXECUTE BLOCK AS DECLARE I INT = 0; BEGIN WHILE (I < 1000) DO BEGIN INSERT INTO T VALUES (:I); I = I + 1; END END");
    $t->commit();

    $src = substr($db->args->database, strlen(Config::$host) + 1);
    $bk = "$src.fbk";
    $dst = "$src.restored.fdb";

    $a = new \FireBird\Service_Connect_Args;
    $a->service_name = Config::$host . ":service_mgr";
    $a->user_name = Config::$user_name;
    $a->password = Config::$password;
    $svc = \FireBird\Service::connect($a);

    print "--- backup_on_server\n";
    $lines = [];
    $svc->backup_on_server($src, $bk, 0, function(string $l) use (&$lines) { $lines[] = $l; });
    var_dump(count($lines) > 0, str_starts_with($lines[0], "gbak:"));

    print "--- restore_on_server\n";
    $lines = [];
    $svc->restore_on_server($bk, $dst, 0, function(string $l) use (&$lines) { $lines[] = $l; });
    var_dump(count($lines) > 0, str_starts_with($lines[0], "gbak:"));

    print "--- without progress\n";
    $svc->backup_on_server($src, $bk);
    $svc->restore_on_server($bk, $dst, \FireBird\Service::RES_REPLACE);

    $ca = new \FireBird\Connect_Args;
    $ca->database = Config::$host . ":$dst";
    args_apply_defaults($ca);
    $db2 = \FireBird\Database::connect($ca);
    var_dump($db2->start_transaction()->query("SELECT COUNT(*) FROM T")->fetch_row()[0]);
    $db2->drop();
})();
?>
--EXPECT--
--- backup_on_server
bool(true)
bool(true)
--- restore_on_server
bool(true)
bool(true)
--- without progress
int(1000)
