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

    Statement &get_statement();
    IBatch *get();
public:
    Batch(Database &dba, size_t sth);
    ~Batch() noexcept;
    void create(zval *args);
    void add(zval *rows, unsigned int num_rows);
    void execute(size_t trh, zval *result);
    void cancel();
    size_t get_sth() const { return sth; }
};

}
