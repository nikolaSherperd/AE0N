#include "aeon.h"
#include <stdio.h>

int main(void) {
    AeonDB *db = NULL;
    AeonConfig config = { .worker_threads = 4, .memory_limit_bytes = 0,
                          .storage_path = NULL };
    AeonStatus st = aeon_open(&config, &db);
    if (st != AEON_OK) {
        fprintf(stderr, "aeon_open: %s\n", aeon_status_string(st));
        return 1;
    }

    AeonEntityId einstein, relativity;
    st = aeon_insert_entity(db, "Albert_Einstein", &einstein);
    if (st == AEON_OK) st = aeon_insert_entity(db, "Relativity_Theory", &relativity);
    if (st == AEON_OK) st = aeon_insert_relation(db, einstein, 25, relativity);

    printf("AEON 0.1: entities=%zu triples=%zu\n",
           aeon_entity_count(db), aeon_triple_count(db));

    if (st == AEON_OK) st = aeon_save_snapshot(db, "aeon.snapshot");
    aeon_close(db);
    if (st != AEON_OK) {
        fprintf(stderr, "operation failed: %s\n", aeon_status_string(st));
        return 1;
    }
    puts("Snapshot written to aeon.snapshot");
    return 0;
}
