#include "aeon_reasoning.h"
#include <stdlib.h>

/* Simple fixed-point transitive closure for correctness-first prototype use. */
AeonStatus aeon_transitive_closure(const AeonTripleStore *in,
                                  AeonPredicateId pred,
                                  AeonTripleStore *out) {
    if (!in || !out || pred == 0) return AEON_ERR_INVALID_ARGUMENT;
    out->count = 0;
    for (size_t i = 0; i < in->count; ++i)
        if (in->items[i].predicate == pred) {
            AeonStatus st = aeon_graph_append(out, in->items[i]);
            if (st != AEON_OK) return st;
        }
    int changed = 1;
    while (changed) {
        changed = 0;
        size_t snapshot = out->count;
        for (size_t i = 0; i < snapshot; ++i) {
            for (size_t j = 0; j < snapshot; ++j) {
                if (out->items[i].object == out->items[j].subject) {
                    AeonEntityId s = out->items[i].subject;
                    AeonEntityId o = out->items[j].object;
                    int exists = 0;
                    for (size_t k = 0; k < out->count; ++k)
                        if (out->items[k].subject == s &&
                            out->items[k].predicate == pred &&
                            out->items[k].object == o) { exists = 1; break; }
                    if (!exists) {
                        AeonTriple t = {s, pred, o, 0};
                        AeonStatus st = aeon_graph_append(out, t);
                        if (st != AEON_OK) return st;
                        changed = 1;
                    }
                }
            }
        }
    }
    return AEON_OK;
}
