--TEST--
UTF8 VARCHAR: strings that fit the byte buffer but have too many characters
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('char_length.inc');

(function(){
    $t = char_length_init();
    $q = $t->prepare("INSERT INTO ST (ID, S) VALUES (?, ?)");
    $id = 1;
    foreach (char_length_values() as $what => $s) {
        try {
            $q->execute($t, $id++, $s);
            out($what, "inserted");
        } catch (\FireBird\Fb_Exception $e) {
            out($what, exception_name($e));
        }
    }

    print_table($t);
    $t->commit();
})();

?>
--EXPECT_EXTERNAL--
char_length.out.txt
