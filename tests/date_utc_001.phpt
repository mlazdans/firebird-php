--TEST--
Zone-less DATE/TIME/TIMESTAMP are bound and fetched in UTC, not date.timezone
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

(function(){
    date_default_timezone_set('Europe/Riga');
    $t = init_tmp_db("", true, false)->start_transaction();

    print "--- 03:30 on the DST start day does not exist in Riga, kept as is\n";
    $v = $t->query("SELECT CAST(? AS TIMESTAMP) FROM RDB\$DATABASE", '2026-03-29 03:30:00')->fetch_row()[0];
    print $v->format('Y-m-d H:i:s e') . " U=" . $v->format('U') . "\n";
    var_dump($t->query("SELECT CAST(CAST(? AS TIMESTAMP) AS VARCHAR(30)) FROM RDB\$DATABASE", '2026-03-29 03:30:00')->fetch_row()[0]);

    print "--- summer TIMESTAMP literal fetches as UTC\n";
    $v = $t->query("SELECT TIMESTAMP '2025-07-15 12:00' FROM RDB\$DATABASE")->fetch_row()[0];
    print $v->format('Y-m-d H:i:s e') . " U=" . $v->format('U') . "\n";

    print "--- DATE and TIME\n";
    $r = $t->query("SELECT DATE '2025-07-15', TIME '13:45:59' FROM RDB\$DATABASE")->fetch_row();
    print $r[0]->format('Y-m-d H:i:s e') . "\n";
    print $r[1]->format('H:i:s e') . " " . ($r[1]->format('Y-m-d') === gmdate('Y-m-d') ? "today UTC" : "wrong date") . "\n";

    print "--- a zone in the string wins over UTC (its wall-clock is stored)\n";
    var_dump($t->query("SELECT CAST(CAST(? AS TIMESTAMP) AS VARCHAR(30)) FROM RDB\$DATABASE", '2025-07-15 12:00:00 +03:00')->fetch_row()[0]);

    print "--- DateTime objects: fields as written, zone ignored, object untouched\n";
    $d = new \DateTime('2025-07-15 12:00:00', new \DateTimeZone('Asia/Tokyo'));
    var_dump($t->query("SELECT CAST(CAST(? AS TIMESTAMP) AS VARCHAR(30)) FROM RDB\$DATABASE", $d)->fetch_row()[0]);
    print $d->format('Y-m-d H:i:s e') . "\n";

    $t->commit();
})();
?>
--EXPECT--
--- 03:30 on the DST start day does not exist in Riga, kept as is
2026-03-29 03:30:00 UTC U=1774755000
string(24) "2026-03-29 03:30:00.0000"
--- summer TIMESTAMP literal fetches as UTC
2025-07-15 12:00:00 UTC U=1752580800
--- DATE and TIME
2025-07-15 00:00:00 UTC
13:45:59 UTC today UTC
--- a zone in the string wins over UTC (its wall-clock is stored)
string(24) "2025-07-15 12:00:00.0000"
--- DateTime objects: fields as written, zone ignored, object untouched
string(24) "2025-07-15 12:00:00.0000"
2025-07-15 12:00:00 Asia/Tokyo
