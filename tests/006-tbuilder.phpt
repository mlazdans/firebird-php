--TEST--
FireBird: transaction builder
--SKIPIF--
<?php include("skipif.inc"); ?>
--FILE--
<?php declare(strict_types = 1);

namespace FireBirdTests;

require_once('functions.inc');

(function(){
    $db = init_tmp_db();

    $is_ReadConsistency_enabled = is_ReadConsistency_enabled($db);

    $builders = [
        // read_only, ignore_limbo, auto_commit, no_auto_undo, isolation, wait
        [false, false, true, true, 'isolation_snapshot_table_stability', 9970],
        [false, true, true, false, 'isolation_snapshot_table_stability', 0],
        [false, false, false, false, 'isolation_read_committed_no_record_version', 3229],
        [true, false, false, false, 'isolation_read_committed_record_version', 0],
        [true, true, false, true, 'isolation_read_committed_read_consistency', 0],
        [false, false, true, true, 'isolation_read_committed_read_consistency', 0],
        [true, false, false, false, 'isolation_read_committed_no_record_version', 23926],
        [true, false, false, false, 'isolation_read_committed_read_consistency', 0],
        [false, true, true, false, 'isolation_snapshot_table_stability', 0],
        [false, false, false, true, 'isolation_read_committed_record_version', 0],
        [true, false, true, true, 'isolation_read_committed_read_consistency', 0],
        [false, true, false, false, 'isolation_snapshot', 0],
        [false, true, false, false, 'isolation_read_committed_no_record_version', 9908],
        [false, false, false, true, 'isolation_read_committed_record_version', 0],
        [false, true, false, false, 'isolation_snapshot_table_stability', 0],
        [true, false, false, false, 'isolation_read_committed_no_record_version', 0],
        [true, false, false, true, 'isolation_snapshot', 3433],
        [true, true, true, true, 'isolation_snapshot_table_stability', 27470],
        [false, false, false, false, 'isolation_snapshot_table_stability', 18080],
        [false, false, true, false, 'isolation_read_committed_no_record_version', 5992],
        [false, true, true, false, 'isolation_read_committed_record_version', 0],
        [true, true, true, true, 'isolation_read_committed_read_consistency', 0],
        [false, false, false, false, 'isolation_read_committed_read_consistency', 31671],
        [true, false, false, true, 'isolation_snapshot_table_stability', 6474],
        [false, true, false, false, 'isolation_read_committed_read_consistency', 25705],
        [true, true, true, true, 'isolation_read_committed_no_record_version', 15215],
        [true, true, false, false, 'isolation_read_committed_read_consistency', 0],
        [true, false, false, true, 'isolation_read_committed_read_consistency', 0],
        [false, true, true, false, 'isolation_snapshot', 23511],
        [false, false, false, false, 'isolation_read_committed_no_record_version', 0],
        [true, true, true, true, 'isolation_snapshot_table_stability', 15080],
        [false, true, true, false, 'isolation_read_committed_record_version', 30448],
        [true, true, false, false, 'isolation_read_committed_no_record_version', 15220],
        [true, false, false, true, 'isolation_read_committed_no_record_version', 0],
        [false, false, true, false, 'isolation_read_committed_read_consistency', 21608],
        [false, false, false, true, 'isolation_read_committed_record_version', 0],
        [false, true, true, false, 'isolation_read_committed_no_record_version', 0],
        [true, false, false, false, 'isolation_snapshot', 0],
        [true, false, false, true, 'isolation_snapshot', 32186],
        [true, true, false, true, 'isolation_read_committed_no_record_version', 0],
        [false, false, false, false, 'isolation_snapshot_table_stability', 0],
        [false, true, true, false, 'isolation_snapshot', 26919],
        [false, true, false, false, 'isolation_snapshot_table_stability', 11641],
        [false, false, false, false, 'isolation_snapshot_table_stability', 13248],
        [false, true, false, false, 'isolation_snapshot_table_stability', 27273],
        [false, false, true, false, 'isolation_read_committed_read_consistency', 0],
        [true, false, true, false, 'isolation_snapshot', 27066],
        [true, false, true, true, 'isolation_snapshot_table_stability', 15616],
        [false, true, false, true, 'isolation_snapshot_table_stability', 0],
        [true, false, false, false, 'isolation_snapshot', 0],
        [true, true, false, true, 'isolation_read_committed_read_consistency', 0],
        [false, true, false, true, 'isolation_read_committed_read_consistency', 0],
        [false, true, true, false, 'isolation_read_committed_record_version', 4578],
        [false, false, true, true, 'isolation_read_committed_no_record_version', 0],
        [true, false, true, true, 'isolation_read_committed_no_record_version', 19705],
        [false, false, false, true, 'isolation_read_committed_no_record_version', 0],
        [true, false, false, false, 'isolation_snapshot_table_stability', 19790],
        [true, false, false, false, 'isolation_snapshot', 0],
        [false, false, false, true, 'isolation_read_committed_no_record_version', 0],
        [false, false, false, true, 'isolation_snapshot', 0],
        [true, false, false, false, 'isolation_snapshot_table_stability', 7625],
        [false, false, false, false, 'isolation_snapshot_table_stability', 27207],
        [true, false, true, false, 'isolation_snapshot', 0],
        [false, true, false, true, 'isolation_snapshot', 0],
        [false, false, false, true, 'isolation_read_committed_record_version', 0],
        [false, false, true, true, 'isolation_read_committed_read_consistency', 29968],
        [false, false, true, true, 'isolation_read_committed_read_consistency', 6387],
        [false, true, false, false, 'isolation_read_committed_no_record_version', 25298],
        [true, true, true, true, 'isolation_snapshot_table_stability', 0],
        [true, false, true, true, 'isolation_snapshot', 0],
        [false, true, true, true, 'isolation_snapshot', 32686],
        [false, true, false, true, 'isolation_snapshot', 21038],
        [true, true, true, false, 'isolation_read_committed_read_consistency', 4849],
        [false, true, false, true, 'isolation_snapshot', 19718],
        [true, false, true, false, 'isolation_read_committed_no_record_version', 0],
        [true, false, false, true, 'isolation_snapshot', 17839],
        [false, false, false, true, 'isolation_read_committed_record_version', 14410],
        [false, false, false, true, 'isolation_read_committed_read_consistency', 627],
        [false, false, false, false, 'isolation_read_committed_no_record_version', 0],
        [true, false, true, false, 'isolation_snapshot', 0],
        [true, true, true, true, 'isolation_snapshot', 27863],
        [true, true, true, false, 'isolation_snapshot', 16013],
        [true, true, false, false, 'isolation_read_committed_record_version', 30637],
        [true, false, false, true, 'isolation_snapshot_table_stability', 0],
        [true, true, true, false, 'isolation_snapshot_table_stability', 0],
        [true, true, false, false, 'isolation_read_committed_no_record_version', 0],
        [false, false, true, false, 'isolation_snapshot', 12810],
        [false, true, true, false, 'isolation_snapshot_table_stability', 0],
        [false, false, false, true, 'isolation_read_committed_read_consistency', 10906],
        [false, false, false, true, 'isolation_snapshot_table_stability', 0],
        [false, false, true, true, 'isolation_read_committed_no_record_version', 31116],
        [false, false, true, true, 'isolation_read_committed_no_record_version', 0],
        [false, false, true, false, 'isolation_read_committed_read_consistency', 20634],
        [false, true, false, true, 'isolation_snapshot_table_stability', 12902],
        [true, true, true, false, 'isolation_snapshot', 0],
        [false, false, false, false, 'isolation_snapshot', 0],
        [true, false, false, false, 'isolation_snapshot', 0],
        [true, false, false, false, 'isolation_read_committed_no_record_version', 0],
        [false, false, true, true, 'isolation_read_committed_no_record_version', 1056],
        [true, false, false, false, 'isolation_read_committed_no_record_version', 0],
    ];

    $test_count = count($builders);
    for($i = 0; $i < $test_count; $i++){
        [$ro, $limbo, $ac, $nau, $iso, $wait] = $builders[$i];
        $b = (new \FireBird\Transaction_Builder)->read_only($ro)->ignore_limbo($limbo)->auto_commit($ac)->no_auto_undo($nau)->$iso()->wait($wait);
        $t1 = $db->start_transaction($b);
        if(!$t1) {
            $b->dump_state();
            print_error_and_die("start t1", $t1);
        }
        $q = $t1->query('SELECT * FROM MON$TRANSACTIONS WHERE MON$TRANSACTION_ID = CURRENT_TRANSACTION') or print_error_and_die("query", $t1);
        $row = $q->fetch_array();

        if(false === $row) {
            print_error_and_die("fetch", $q);
        }

        unstrip_fb_specials($row);

        if(cmp_builder($b, $row, $is_ReadConsistency_enabled)){
            print "Error at test: $i\n";
            $b->dump_state();
        }

        $t1->rollback();
    }
    print "Transaction builder $test_count random builds\n";
})();

?>
--EXPECT--
Transaction builder 100 random builds