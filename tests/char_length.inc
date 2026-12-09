<?php declare(strict_types = 1);

// Shared by char_length_*.phpt: a UTF8 VARCHAR(5) has room for 5 characters
// in a 20-byte buffer (4 bytes per character). The bind step checks bytes,
// the server checks characters.

namespace FireBirdTests;

require_once('functions.inc');

function char_length_values(): array
{
    return [
        "5 x A" => str_repeat("A", 5),
        "5 x Ā (10 bytes)" => str_repeat("Ā", 5),
        "20 x A" => str_repeat("A", 20),
        "10 x Ā (20 bytes)" => str_repeat("Ā", 10),
        "21 x A" => str_repeat("A", 21),
    ];
}

function char_length_init(): \FireBird\Database_Transaction
{
    $t = init_tmp_db("UTF8")->start_transaction();
    $t->execute("CREATE TABLE ST (ID INTEGER, S VARCHAR(5))");
    $t->commit_ret();

    return $t;
}

function exception_name(\Throwable $e): string
{
    return substr(strrchr(get_class($e), "\\"), 1) . ": " . str_replace("\n", "; ", $e->getMessage());
}

// One output line: label padded by characters (printf pads bytes), then the result
function out(string $label, string $result): void
{
    echo $label, str_repeat(" ", 18 - preg_match_all('/./u', $label)), $result, "\n";
}

function print_table(\FireBird\Queryable $t): void
{
    $q = $t->query("SELECT ID, S FROM ST ORDER BY ID");
    while ($r = $q->fetch_row()) {
        out("table", "ID=$r[0] S=$r[1]");
    }
}
