#ifndef AEON_INTERNAL_H
#define AEON_INTERNAL_H
#include "aeon.h"
#include "aeon_graph.h"
#include <stddef.h>

typedef struct {
    AeonEntityId id;
    char *label;
} AeonEntityRecord;

struct AeonDB {
    AeonEntityRecord *entities;
    size_t entity_count, entity_capacity;
    AeonTripleStore graph;
    AeonEntityId next_entity_id;
    AeonVersion version;
    uint64_t memory_limit;
    uint32_t worker_threads;
};

AeonStatus aeon_reserve(void **ptr, size_t *capacity,
                        size_t needed, size_t element_size);
#endif
