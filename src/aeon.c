#include "aeon_internal.h"
#include <stdlib.h>
#include <string.h>

const char *aeon_status_string(AeonStatus s) {
    switch (s) {
        case AEON_OK: return "ok";
        case AEON_ERR_INVALID_ARGUMENT: return "invalid argument";
        case AEON_ERR_OUT_OF_MEMORY: return "out of memory";
        case AEON_ERR_NOT_FOUND: return "not found";
        case AEON_ERR_IO: return "I/O error";
        case AEON_ERR_UNSUPPORTED: return "unsupported";
        case AEON_ERR_CORRUPT: return "corrupt data";
        default: return "unknown error";
    }
}
AeonStatus aeon_reserve(void **ptr, size_t *cap, size_t needed, size_t elem) {
    if (needed <= *cap) return AEON_OK;
    if (elem && needed > SIZE_MAX / elem) return AEON_ERR_OUT_OF_MEMORY;
    size_t n = *cap ? *cap : 16;
    while (n < needed) {
        if (n > SIZE_MAX / 2) { n = needed; break; }
        n *= 2;
    }
    void *p = realloc(*ptr, n * elem);
    if (!p) return AEON_ERR_OUT_OF_MEMORY;
    *ptr = p; *cap = n;
    return AEON_OK;
}
AeonStatus aeon_open(const AeonConfig *c, AeonDB **out) {
    if (!out) return AEON_ERR_INVALID_ARGUMENT;
    *out = NULL;
    AeonDB *db = (AeonDB *)calloc(1, sizeof(*db));
    if (!db) return AEON_ERR_OUT_OF_MEMORY;
    db->next_entity_id = 1;
    db->worker_threads = c && c->worker_threads ? c->worker_threads : 1;
    db->memory_limit = c ? c->memory_limit_bytes : 0;
    *out = db;
    return AEON_OK;
}
AeonStatus aeon_close(AeonDB *db) {
    if (!db) return AEON_ERR_INVALID_ARGUMENT;
    for (size_t i = 0; i < db->entity_count; ++i) free(db->entities[i].label);
    free(db->entities);
    aeon_graph_destroy(&db->graph);
    free(db);
    return AEON_OK;
}
AeonStatus aeon_insert_entity(AeonDB *db, const char *label, AeonEntityId *id) {
    if (!db || !label || !id) return AEON_ERR_INVALID_ARGUMENT;
    AeonStatus st = aeon_reserve((void **)&db->entities, &db->entity_capacity,
                                 db->entity_count + 1, sizeof(*db->entities));
    if (st != AEON_OK) return st;
    size_t n = strlen(label) + 1;
    char *copy = (char *)malloc(n);
    if (!copy) return AEON_ERR_OUT_OF_MEMORY;
    memcpy(copy, label, n);
    AeonEntityId new_id = db->next_entity_id++;
    db->entities[db->entity_count++] = (AeonEntityRecord){new_id, copy};
    db->version++;
    *id = new_id;
    return AEON_OK;
}
AeonStatus aeon_insert_relation(AeonDB *db, AeonEntityId s,
                                AeonPredicateId p, AeonEntityId o) {
    if (!db || s == 0 || o == 0 || p == 0) return AEON_ERR_INVALID_ARGUMENT;
    AeonTriple t = {s, p, o, ++db->version};
    return aeon_graph_append(&db->graph, t);
}
size_t aeon_entity_count(const AeonDB *db) { return db ? db->entity_count : 0; }
size_t aeon_triple_count(const AeonDB *db) { return db ? db->graph.count : 0; }
AeonStatus aeon_get_entity_label(const AeonDB *db, AeonEntityId id, const char **out) {
    if (!db || !out) return AEON_ERR_INVALID_ARGUMENT;
    for (size_t i = 0; i < db->entity_count; ++i)
        if (db->entities[i].id == id) { *out = db->entities[i].label; return AEON_OK; }
    return AEON_ERR_NOT_FOUND;
}
size_t aeon_find_outgoing(const AeonDB *db, AeonEntityId subject,
                          AeonTriple *out, size_t capacity) {
    if (!db || (!out && capacity)) return 0;
    size_t found = 0;
    for (size_t i = 0; i < db->graph.count; ++i) {
        if (db->graph.items[i].subject == subject) {
            if (found < capacity) out[found] = db->graph.items[i];
            found++;
        }
    }
    return found;
}
