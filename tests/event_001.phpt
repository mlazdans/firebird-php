--TEST--
Database::on_event(), consume_events(), wait_events(), Event::cancel()
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

function post(\FireBird\Database $db, string ...$names): void {
    $t = $db->start_transaction();
    foreach ($names as $n) $t->execute("EXECUTE BLOCK AS BEGIN POST_EVENT '$n'; END");
    $t->commit();
}

// Events arrive asynchronously: wait until the totals match, at most 5 s
function drain(\FireBird\Database $db, array &$got, array $want): void {
    $end = microtime(true) + 5;
    while ($got != $want && microtime(true) < $end) $db->wait_events(500);
    ksort($got);
    var_dump($got);
}

(function(){
    $db = init_tmp_db();
    $got = [];
    $h = function(int $count, \FireBird\Event $ev) use (&$got) {
        $got[$ev->name] = ($got[$ev->name] ?? 0) + $count;
    };
    $e1 = $db->on_event("EV1", $h);
    $e2 = $db->on_event("EV2", $h);
    var_dump($e1->name, $e1->database === $db);

    hl("before any post");
    usleep(100000);
    var_dump($db->consume_events());

    hl("one transaction");
    post($db, 'EV1', 'EV1', 'EV2');
    drain($db, $got, ['EV1' => 2, 'EV2' => 1]);

    hl("posted while not consuming");
    $got = [];
    for ($i = 0; $i < 20; $i++) post($db, 'EV2');
    drain($db, $got, ['EV2' => 20]);

    hl("cancel");
    $got = [];
    $e2->cancel();
    $e2->cancel();
    post($db, 'EV2');
    var_dump($db->wait_events(300), $got);

    hl("timeout");
    $t0 = microtime(true);
    var_dump($db->wait_events(200));
    var_dump(microtime(true) - $t0 >= 0.19);

    hl("handler throws");
    $e3 = $db->on_event("EV3", function(int $count) { throw new \Exception("EV3 $count"); });
    usleep(100000);
    $db->consume_events();
    post($db, 'EV3', 'EV1');
    $got = [];
    try {
        while (true) $db->wait_events(5000);
    } catch (\Exception $e) {
        var_dump($e->getMessage());
    }
    // the trace holds the event too
    unset($e3, $e);
    drain($db, $got, ['EV1' => 1]);

    hl("freed event is cancelled");
    unset($e1);
    var_dump($db->wait_events());

    hl("disconnect");
    $args = new \FireBird\Connect_Args;
    args_apply_defaults($args);
    $args->database = $db->args->database;
    $db2 = \FireBird\Database::connect($args);
    $e4 = $db2->on_event("EV4", $h);
    $db2->disconnect();
    $e4->cancel();
    try {
        $db2->consume_events();
    } catch (\FireBird\Fb_Logic_Exception $e) {
        var_dump($e->getMessage());
    }

    hl("bad name");
    try {
        $db->on_event("", $h);
    } catch (\FireBird\Fb_Value_Exception $e) {
        var_dump($e->getMessage());
    }
})();

?>
--EXPECT--
string(3) "EV1"
bool(true)
=============================== before any post ================================
int(0)
=============================== one transaction ================================
array(2) {
  ["EV1"]=>
  int(2)
  ["EV2"]=>
  int(1)
}
========================== posted while not consuming ==========================
array(1) {
  ["EV2"]=>
  int(20)
}
==================================== cancel ====================================
int(0)
array(0) {
}
=================================== timeout ====================================
int(0)
bool(true)
================================ handler throws ================================
string(5) "EV3 1"
array(1) {
  ["EV1"]=>
  int(1)
}
=========================== freed event is cancelled ===========================
int(0)
================================== disconnect ==================================
string(46) "invalid database handle (no active connection)"
=================================== bad name ===================================
string(38) "Event name must be 1 to 255 bytes long"
