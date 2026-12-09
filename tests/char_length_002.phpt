--TEST--
UTF8 VARCHAR in a batch: strings that fit the byte buffer but have too many characters
--SKIPIF--
<?php include("skipif.inc"); ?>
--XFAIL--
Firebird (5.0.2) checks string length and encoding only for the first row of a batch execute(): later rows are stored as given
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('char_length.inc');

(function(){
    $t = char_length_init();
    $args = new \FireBird\Batch_Args;
    $args->multi_error = true;
    $b = $t->prepare("INSERT INTO ST (ID, S) VALUES (?, ?)")->create_batch($args);
    // Rows rejected by add() are not in the batch: the rest are reported after execute()
    $results = [];
    $rows = [];
    $id = 1;
    foreach (char_length_values() as $what => $s) {
        try {
            $b->add($id++, $s);
            $rows[] = $what;
        } catch (\FireBird\Fb_Exception $e) {
            $results[$what] = exception_name($e);
        }
    }

    $r = $b->execute($t);
    foreach ($rows as $row => $what) {
        $results[$what] = isset($r->errors[$row]) ? exception_name($r->errors[$row]) : "inserted";
    }

    foreach (char_length_values() as $what => $s) {
        out($what, $results[$what]);
    }

    print_table($t);
    $t->commit();
})();

?>
--EXPECT_EXTERNAL--
char_length.out.txt
