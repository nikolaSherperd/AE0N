#include "aeon_graph.h"
#include <stdlib.h>
#include <string.h>

AeonStatus aeon_graph_append(AeonTripleStore *s, AeonTriple t) {
    if (!s) return AEON_ERR_INVALID_ARGUMENT;
    if (s->count == s->capacity) {
        size_t cap = s->capacity ? s->capacity * 2 : 256;
        if (cap < s->capacity || cap > SIZE_MAX / sizeof(*s->items))
            return AEON_ERR_OUT_OF_MEMORY;
        void *p = realloc(s->items, cap * sizeof(*s->items));
        if (!p) return AEON_ERR_OUT_OF_MEMORY;
        s->items = (AeonTriple *)p; s->capacity = cap;
    }
    s->items[s->count++] = t;
    return AEON_OK;
}
void aeon_graph_destroy(AeonTripleStore *s) {
    if (s) { free(s->items); memset(s, 0, sizeof(*s)); }
}
