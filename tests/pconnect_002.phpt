--TEST--
Database::pconnect(): disabled by default, max_persistent is system only
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

(function(){
    var_dump(ini_get('firebird.max_persistent'));
    var_dump(ini_set('firebird.max_persistent', '5'));

    $args = new \FireBird\Connect_Args;
    args_apply_defaults($args);
    $args->database = 'unused';
    try {
        \FireBird\Database::pconnect($args);
    } catch (\FireBird\Fb_Logic_Exception $e) {
        print $e->getMessage() . "\n";
    }
})();

?>
--EXPECT--
string(1) "0"
bool(false)
Persistent connections are disabled, see firebird.max_persistent
