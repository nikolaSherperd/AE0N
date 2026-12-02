#ifndef AEON_GRAPH_H
#define AEON_GRAPH_H
#include "aeon_types.h"
#include <stddef.h>

typedef struct {
    AeonTriple *items;
    size_t count;
    size_t capacity;
} AeonTripleStore;

AeonStatus aeon_graph_append(AeonTripleStore *store, AeonTriple triple);
void aeon_graph_destroy(AeonTripleStore *store);
#endif
