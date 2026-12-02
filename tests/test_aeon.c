#include "aeon.h"
#include "aeon_memory.h"
#include "aeon_runtime.h"
#include <assert.h>
#include <stdio.h>

static void increment(size_t i, void *ctx) {
    (void)i;
    (*(int *)ctx)++;
}

int main(void) {
    AeonDB *db = NULL;
    AeonConfig cfg = {0};
    assert(aeon_open(&cfg, &db) == AEON_OK);

    AeonEntityId a, b;
    assert(aeon_insert_entity(db, "A", &a) == AEON_OK);
    assert(aeon_insert_entity(db, "B", &b) == AEON_OK);
    assert(aeon_insert_relation(db, a, 1, b) == AEON_OK);
    assert(aeon_entity_count(db) == 2);
    assert(aeon_triple_count(db) == 1);

    AeonTriple result[2];
    assert(aeon_find_outgoing(db, a, result, 2) == 1);
    assert(result[0].object == b);

    assert(aeon_save_snapshot(db, "aeon_test.snapshot") == AEON_OK);
    AeonDB *db2 = NULL;
    assert(aeon_open(&cfg, &db2) == AEON_OK);
    assert(aeon_load_snapshot(db2, "aeon_test.snapshot") == AEON_OK);
    assert(aeon_entity_count(db2) == 2);
    assert(aeon_triple_count(db2) == 1);

    int count = 0;
    assert(aeon_parallel_for(100, increment, &count) == AEON_OK);
    assert(count == 100);

    aeon_close(db2);
    aeon_close(db);
    remove("aeon_test.snapshot");
    puts("AEON tests passed");
    return 0;
}
