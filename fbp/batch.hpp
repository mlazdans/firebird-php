#pragma once

#include <vector>
#include <firebird/Interface.h>

#include "./base.hpp"
#include "../firebird_php.hpp"

extern "C" {

typedef struct firebird_batch {
    size_t dbh;
    size_t bah;
    zend_object std;
} firebird_batch;

fbp_declare_object_accessor(firebird_batch);

int FireBird_Batch_create(zval *self, zval *statement, zval *args);
void register_FireBird_Batch_object_handlers();

extern firebird_xpb_zmap fbp_batch_zmap;

}

using namespace Firebird;

namespace FBP {

class Database;
class Statement;

// IStatement::createBatch(). The IBatch needs its statement until execute: Firebird
// fails with "invalid request handle" once the statement is freed. The remote client
// keeps one batch per statement: a second one mixes its rows into the first.
// Blobs added since execute()/cancel(); last_id is the last batch blob ID handed out
struct Batch_Blob_Stats {
    uint64_t count = 0, bytes = 0;
    unsigned align = 0;
    uint64_t last_id = 0;
};

class Batch: Base
{
    Batch(const Batch&) = delete;
    Batch& operator=(const Batch&) = delete;
private:
    Database &dba;
    size_t sth;
    IBatch *batch = nullptr;
    unsigned msg_len = 0, aligned_len = 0;
    std::vector<unsigned char> rows;
    uint64_t pending_bytes = 0, total_bytes = 0; // Row data: since execute()/cancel(), since created
    Batch_Blob_Stats blob_stats;

    Statement &get_statement();
    IBatch *get();
public:
    Batch(Database &dba, size_t sth);
    ~Batch();
    void create(zval *args);
    void add(zval *rows, unsigned int num_rows);
    void execute(size_t trh, zval *result);
    void cancel();
    size_t get_sth() const { return sth; }
    uint64_t get_pending_bytes() const { return pending_bytes; }
    uint64_t get_total_bytes() const { return total_bytes; }
    const Batch_Blob_Stats &get_blob_stats() const { return blob_stats; }
};

}
