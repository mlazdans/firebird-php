--TEST--
Service::shutdown() / online()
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
    $db = \FireBird\Database::create($ca);

    $path = substr($ca->database, strlen(Config::$host) + 1);
    $a = new \FireBird\Connect_Args;
    $a->database = $ca->database;
    args_apply_defaults($a);

    print "--- attachments method fails while attached\n";
    $svc = svc();
    try {
        $svc->shutdown($path, \FireBird\Db_Shutdown_Method::Attachments, 1, \FireBird\Db_Shutdown_Mode::Full);
    } catch (\FireBird\Fb_Server_Exception $e) {
        print $e->getMessage() . "\n";
    }
    try {
        $svc->get_server_info();
    } catch (\FireBird\Fb_Logic_Exception $e) {
        print $e->getMessage() . "\n";
    }

    print "--- force shutdown\n";
    $svc = svc();
    try {
        $svc->shutdown($path, \FireBird\Db_Shutdown_Method::Force, 32768);
    } catch (\ValueError $e) {
        print $e->getMessage() . "\n";
    }
    $svc->shutdown($path, \FireBird\Db_Shutdown_Method::Force, 0, \FireBird\Db_Shutdown_Mode::Full);
    try {
        $db->start_transaction();
    } catch (\FireBird\Fb_Server_Exception $e) {
        print $e->getMessage() . "\n";
    }
    unset($db);
    try {
        \FireBird\Database::connect($a);
    } catch (\FireBird\Fb_Server_Exception $e) {
        print str_replace($path, "PATH", $e->getMessage()) . "\n";
    }

    print "--- online multi, then normal\n";
    $svc->online($path, \FireBird\Db_Online_Mode::Multi);
    \FireBird\Database::connect($a)->disconnect();
    $svc->online($path);
    \FireBird\Database::connect($a)->drop();
    print "ok\n";
})();
?>
--EXPECT--
--- attachments method fails while attached
database shutdown unsuccessful
Service is not connected
--- force shutdown
FireBird\Service::shutdown(): Argument #3 ($timeout) must be between 0 and 32767
connection shutdown
Database is shutdown.
database PATH shutdown
--- online multi, then normal
ok
