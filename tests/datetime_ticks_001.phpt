--TEST--
FETCH_DATETIME_TICKS: fetching and binding date/time as Firebird ticks, edge cases
--SKIPIF--
<?php include("skipif.inc"); ?>
--INI--
date.timezone=Europe/Riga
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

use const FireBird\FETCH_DATETIME_TICKS;
use const FireBird\TICKS_PER_SECOND;
use const FireBird\TICKS_PER_DAY;

require_once('functions.inc');

// Ticks since 0001-01-01 00:00 UTC, computed independently of Firebird
function ticks(string $ts): int
{
    $utc = new \DateTimeZone('UTC');
    $d = new \DateTime($ts, $utc);
    $days = (new \DateTime('0001-01-01', $utc))->diff($d)->days;
    $secs = (int)$d->format('G') * 3600 + (int)$d->format('i') * 60 + (int)$d->format('s');
    return $days * TICKS_PER_DAY + $secs * TICKS_PER_SECOND + intdiv((int)$d->format('u'), 100);
}

function fetch_ticks(\FireBird\Transaction $t, string $sql, mixed ...$args): mixed
{
    try {
        return $t->query($sql, ...$args)->set_fetch_flags(FETCH_DATETIME_TICKS)->fetch_row()[0];
    } catch (\Throwable $e) {
        return get_class($e) . ": " . $e->getMessage();
    }
}

function check(string $label, mixed $got, mixed $expected): void
{
    printf("%s: %s\n", $label, $got === $expected ? 'OK' : 'FAIL, got ' . var_export($got, true) . ', expected ' . var_export($expected, true));
}

(function(){
    $t = init_tmp_db("", true, false)->start_transaction();

    echo "-- constants\n";
    var_dump(TICKS_PER_SECOND, TICKS_PER_DAY);

    echo "-- fetch\n";
    $max = (2973483 + 678575 + 1) * TICKS_PER_DAY - 1;
    $cases = [
        ["TIMESTAMP '0001-01-01 00:00:00.0000'", 0],
        ["TIMESTAMP '0001-01-01 00:00:00.0001'", 1],
        ["TIMESTAMP '9999-12-31 23:59:59.9999'", $max],
        ["DATE '0001-01-01'", 0],
        ["DATE '9999-12-31'", $max + 1 - TICKS_PER_DAY],
        ["DATE '1858-11-17'", ticks('1858-11-17')],
        ["DATE '1970-01-01'", 719162 * TICKS_PER_DAY],
        ["DATE '1610-01-01'", ticks('1610-01-01')],
        ["DATE '1582-10-10'", ticks('1582-10-10')],
        ["DATE '2024-02-29'", ticks('2024-02-29')],
        ["TIMESTAMP '2026-11-23 12:34:56.7891'", ticks('2026-11-23 12:34:56.789100')],
        ["TIME '00:00:00.0000'", 0],
        ["TIME '00:00:00.0001'", 1],
        ["TIME '23:59:59.9999'", TICKS_PER_DAY - 1],
        ["TIME '12:00:00'", TICKS_PER_DAY / 2],
        // WITH TIME ZONE: UTC ticks, the zone is dropped
        ["TIMESTAMP '2026-11-23 14:34:56.7891 +02:00'", ticks('2026-11-23 12:34:56.789100')],
        ["TIMESTAMP '2026-11-23 12:34:56.7891 Europe/Riga'", ticks('2026-11-23 10:34:56.789100')],
        ["TIMESTAMP '2026-07-01 12:00:00 Europe/Riga'", ticks('2026-07-01 09:00:00')],
        ["TIMESTAMP '0001-01-01 00:00:00 UTC'", 0],
        ["TIMESTAMP '9999-12-31 23:59:59.9999 UTC'", $max],
        ["TIME '14:00:00 +02:00'", ticks('1970-01-01 12:00') - 719162 * TICKS_PER_DAY],
        ["TIME '01:00:00 +02:00'", ticks('1970-01-01 23:00') - 719162 * TICKS_PER_DAY],
        ["CAST(NULL AS TIMESTAMP)", null],
        ["CAST(NULL AS TIME WITH TIME ZONE)", null],
    ];
    foreach ($cases as [$expr, $expected]) {
        check($expr, fetch_ticks($t, "SELECT $expr FROM RDB\$DATABASE"), $expected);
    }

    echo "-- flags reset to 0 gives DateTime again\n";
    $q = $t->query("SELECT TIMESTAMP '2026-11-23 12:00' FROM RDB\$DATABASE UNION ALL SELECT TIMESTAMP '2026-11-24 12:00' FROM RDB\$DATABASE");
    var_dump($q->set_fetch_flags(FETCH_DATETIME_TICKS)->fetch_row()[0]);
    var_dump($q->set_fetch_flags(0)->fetch_row()[0]->format('Y-m-d H:i:s'));

    echo "-- scrollable cursor\n";
    $c = $t->open_scrollable_cursor("SELECT DATE '2026-11-23' D FROM RDB\$DATABASE");
    check("fetch_first", $c->set_fetch_flags(FETCH_DATETIME_TICKS)->fetch_first()->D, ticks('2026-11-23'));

    echo "-- bind round trip\n";
    foreach (['TIMESTAMP', 'DATE', 'TIME', 'TIMESTAMP WITH TIME ZONE', 'TIME WITH TIME ZONE'] as $type) {
        $is_time = str_starts_with($type, 'TIME ') || $type === 'TIME';
        $values = $is_time ? [0, 1, TICKS_PER_DAY - 1] : [0, $max];
        if ($type === 'DATE') $values = [0, $max + 1 - TICKS_PER_DAY];
        if ($type === 'TIMESTAMP' || $type === 'TIMESTAMP WITH TIME ZONE') $values[] = 1;
        foreach ($values as $v) {
            check("$type $v", fetch_ticks($t, "SELECT CAST(? AS $type) FROM RDB\$DATABASE", $v), $v);
        }
    }

    echo "-- bind DATE drops the time part\n";
    check("DATE max", fetch_ticks($t, "SELECT CAST(? AS DATE) FROM RDB\$DATABASE", $max), $max + 1 - TICKS_PER_DAY);
    check("DATE 1 tick", fetch_ticks($t, "SELECT CAST(? AS DATE) FROM RDB\$DATABASE", 1), 0);

    echo "-- bind WITH TIME ZONE stores UTC with zone +00:00\n";
    var_dump($t->query("SELECT CAST(CAST(? AS TIMESTAMP WITH TIME ZONE) AS VARCHAR(60)) FROM RDB\$DATABASE", ticks('2026-11-23 12:34:56.789100'))->fetch_row()[0]);
    var_dump($t->query("SELECT CAST(CAST(? AS TIME WITH TIME ZONE) AS VARCHAR(60)) FROM RDB\$DATABASE", TICKS_PER_DAY - 1)->fetch_row()[0]);
    var_dump($t->query("SELECT CAST(? AS TIMESTAMP WITH TIME ZONE) FROM RDB\$DATABASE", ticks('2026-11-23 12:34:56.789100'))->fetch_row()[0]->format('Y-m-d H:i:s.u P'));

    echo "-- bind zone-less TIMESTAMP gives the same wall clock as fetched\n";
    var_dump($t->query("SELECT CAST(? AS TIMESTAMP) FROM RDB\$DATABASE", ticks('2026-11-23 12:34:56.789100'))->fetch_row()[0]->format('Y-m-d H:i:s.u'));

    echo "-- bind out of range\n";
    foreach ([
        ['TIMESTAMP', -1], ['TIMESTAMP', $max + 1], ['TIMESTAMP', PHP_INT_MAX], ['TIMESTAMP', PHP_INT_MIN],
        ['DATE', -1], ['DATE', $max + 1],
        ['TIME', -1], ['TIME', TICKS_PER_DAY],
        ['TIMESTAMP WITH TIME ZONE', $max + 1], ['TIME WITH TIME ZONE', TICKS_PER_DAY],
    ] as [$type, $v]) {
        echo fetch_ticks($t, "SELECT CAST(? AS $type) FROM RDB\$DATABASE", $v), "\n";
    }

    echo "-- unknown fetch flags\n";
    try {
        $t->query("SELECT 1 FROM RDB\$DATABASE")->set_fetch_flags(1 << 30);
    } catch (\Throwable $e) {
        echo get_class($e), ": ", $e->getMessage(), "\n";
    }
})();

?>
--EXPECT--
-- constants
int(10000)
int(864000000)
-- fetch
TIMESTAMP '0001-01-01 00:00:00.0000': OK
TIMESTAMP '0001-01-01 00:00:00.0001': OK
TIMESTAMP '9999-12-31 23:59:59.9999': OK
DATE '0001-01-01': OK
DATE '9999-12-31': OK
DATE '1858-11-17': OK
DATE '1970-01-01': OK
DATE '1610-01-01': OK
DATE '1582-10-10': OK
DATE '2024-02-29': OK
TIMESTAMP '2026-11-23 12:34:56.7891': OK
TIME '00:00:00.0000': OK
TIME '00:00:00.0001': OK
TIME '23:59:59.9999': OK
TIME '12:00:00': OK
TIMESTAMP '2026-11-23 14:34:56.7891 +02:00': OK
TIMESTAMP '2026-11-23 12:34:56.7891 Europe/Riga': OK
TIMESTAMP '2026-07-01 12:00:00 Europe/Riga': OK
TIMESTAMP '0001-01-01 00:00:00 UTC': OK
TIMESTAMP '9999-12-31 23:59:59.9999 UTC': OK
TIME '14:00:00 +02:00': OK
TIME '01:00:00 +02:00': OK
CAST(NULL AS TIMESTAMP): OK
CAST(NULL AS TIME WITH TIME ZONE): OK
-- flags reset to 0 gives DateTime again
int(639310320000000)
string(19) "2026-11-24 12:00:00"
-- scrollable cursor
fetch_first: OK
-- bind round trip
TIMESTAMP 0: OK
TIMESTAMP 3155378975999999: OK
TIMESTAMP 1: OK
DATE 0: OK
DATE 3155378112000000: OK
TIME 0: OK
TIME 1: OK
TIME 863999999: OK
TIMESTAMP WITH TIME ZONE 0: OK
TIMESTAMP WITH TIME ZONE 3155378975999999: OK
TIMESTAMP WITH TIME ZONE 1: OK
TIME WITH TIME ZONE 0: OK
TIME WITH TIME ZONE 1: OK
TIME WITH TIME ZONE 863999999: OK
-- bind DATE drops the time part
DATE max: OK
DATE 1 tick: OK
-- bind WITH TIME ZONE stores UTC with zone +00:00
string(31) "2026-11-23 12:34:56.7891 +00:00"
string(20) "23:59:59.9999 +00:00"
string(33) "2026-11-23 12:34:56.789100 +00:00"
-- bind zone-less TIMESTAMP gives the same wall clock as fetched
string(26) "2026-11-23 12:34:56.789100"
-- bind out of range
FireBird\Fb_Value_Exception: Argument 1: ticks -1 out of range for TIMESTAMP
FireBird\Fb_Value_Exception: Argument 1: ticks 3155378976000000 out of range for TIMESTAMP
FireBird\Fb_Value_Exception: Argument 1: ticks 9223372036854775807 out of range for TIMESTAMP
FireBird\Fb_Value_Exception: Argument 1: ticks -9223372036854775808 out of range for TIMESTAMP
FireBird\Fb_Value_Exception: Argument 1: ticks -1 out of range for DATE
FireBird\Fb_Value_Exception: Argument 1: ticks 3155378976000000 out of range for DATE
FireBird\Fb_Value_Exception: Argument 1: ticks -1 out of range for TIME
FireBird\Fb_Value_Exception: Argument 1: ticks 864000000 out of range for TIME
FireBird\Fb_Value_Exception: Argument 1: ticks 3155378976000000 out of range for TIMESTAMP WITH TIME ZONE
FireBird\Fb_Value_Exception: Argument 1: ticks 864000000 out of range for TIME WITH TIME ZONE
-- unknown fetch flags
FireBird\Fb_Value_Exception: FireBird\Statement::set_fetch_flags(): Argument #1 ($flags) contains unknown flags
