--TEST--
Service::set_page_buffers() / set_sweep_interval() / set_write_mode() / set_access_mode()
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

function info(\FireBird\Connect_Args $a): void {
    $db = \FireBird\Database::connect($a);
    $i = $db->get_info();
    printf("buffers=%d sweep=%d forced_writes=%d read_only=%d\n",
        $i->set_page_buffers, $i->sweep_interval, $i->forced_writes, $i->db_read_only);
    $db->disconnect();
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
    foreach ([-1, 0x80000000] as $v) {
        try {
            $svc->set_sweep_interval($path, $v);
        } catch (\ValueError $e) {
            print $e->getMessage() . "\n";
        }
    }

    $svc->set_page_buffers($path, 1000);
    $svc->set_sweep_interval($path, 0);
    $svc->set_write_mode($path, \FireBird\Db_Write_Mode::Async);
    $svc->set_access_mode($path, \FireBird\Db_Access_Mode::ReadOnly);
    info($a);

    print "--- read-only blocks other changes\n";
    try {
        $svc->set_sweep_interval($path, 20000);
    } catch (\FireBird\Fb_Server_Exception $e) {
        print $e->getMessage() . "\n";
    }

    $svc = svc();
    $svc->set_access_mode($path, \FireBird\Db_Access_Mode::ReadWrite);
    $svc->set_page_buffers($path, 0);
    $svc->set_sweep_interval($path, 20000);
    $svc->set_write_mode($path, \FireBird\Db_Write_Mode::Sync);
    info($a);

    print "--- below server minimum\n";
    try {
        $svc->set_page_buffers($path, 10);
    } catch (\FireBird\Fb_Server_Exception $e) {
        print $e->getMessage() . "\n";
    }

    \FireBird\Database::connect($a)->drop();
    print "ok\n";
})();
?>
--EXPECT--
FireBird\Service::set_sweep_interval(): Argument #2 ($interval) must be between 0 and 2147483647
FireBird\Service::set_sweep_interval(): Argument #2 ($interval) must be between 0 and 2147483647
buffers=1000 sweep=0 forced_writes=0 read_only=1
--- read-only blocks other changes
attempted update on read-only database
buffers=0 sweep=20000 forced_writes=1 read_only=0
--- below server minimum
bad parameters on attach or create database
Attempt to set in database number of buffers which is out of acceptable range [50:2147483646]
ok