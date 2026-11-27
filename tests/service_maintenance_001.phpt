--TEST--
Service::sweep() / get_server_log_lines() / get_server_log()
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

(function(){
    $ca = new \FireBird\Create_Args;
    $ca->database = gen_random_db_file_name_or_die();
    args_apply_defaults($ca);
    \FireBird\Database::create($ca)->disconnect();

    $path = substr($ca->database, strlen(Config::$host) + 1);
    $a = new \FireBird\Connect_Args;
    $a->database = $ca->database;
    args_apply_defaults($a);

    $svc = svc();
    $svc->sweep($path);

    // Server logs sweep start/finish. Match the file name only: the server logs its
    // own expanded path (on Windows: backslashes, possibly different case)
    $name = basename($path);
    $found = 0;
    $svc->get_server_log_lines(function(string $line) use ($name, &$found) {
        if (stripos($line, $name) !== false) $found++;
    });
    print "logged=" . ($found > 0 ? "yes" : "no") . "\n";

    $f = fopen("php://memory", "w+");
    $svc->get_server_log($f);
    rewind($f);
    print "stream=" . (substr_count(strtolower(stream_get_contents($f)), strtolower($name)) == $found ? "same" : "differs") . "\n";
    fclose($f);

    print "--- throwing from callback stops it\n";
    $n = 0;
    try {
        $svc->get_server_log_lines(function(string $line) use (&$n) {
            if (++$n == 2) throw new \Exception("stop");
        });
    } catch (\Exception $e) {
        print $e->getMessage() . " lines=$n\n";
    }

    print "--- bad database\n";
    $svc = svc();
    try {
        $svc->sweep($path . ".missing");
    } catch (\FireBird\Fb_Server_Exception $e) {
        print strtok($e->getMessage(), "\n") . "\n";
    }

    \FireBird\Database::connect($a)->drop();
    print "ok\n";
})();
?>
--EXPECTF--
logged=yes
stream=same
--- throwing from callback stops it
stop lines=2
--- bad database
I/O error during "%s" operation for file "%s"
ok
