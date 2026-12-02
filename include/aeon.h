#ifndef AEON_H
#define AEON_H

#include "aeon_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct AeonDB AeonDB;

typedef struct {
    uint32_t worker_threads;
    uint64_t memory_limit_bytes; /* 0 means no configured limit */
    const char *storage_path;    /* NULL means memory-only */
} AeonConfig;

AeonStatus aeon_open(const AeonConfig *config, AeonDB **out_db);
AeonStatus aeon_close(AeonDB *db);

AeonStatus aeon_insert_entity(AeonDB *db, const char *label,
                              AeonEntityId *out_id);
AeonStatus aeon_insert_relation(AeonDB *db, AeonEntityId subject,
                                AeonPredicateId predicate,
                                AeonEntityId object);

size_t aeon_entity_count(const AeonDB *db);
size_t aeon_triple_count(const AeonDB *db);
AeonStatus aeon_get_entity_label(const AeonDB *db, AeonEntityId id,
                                 const char **out_label);

/* Returns the number copied; caller owns no memory. */
size_t aeon_find_outgoing(const AeonDB *db, AeonEntityId subject,
                          AeonTriple *out, size_t capacity);

/* Persist a portable snapshot. This is a starter snapshot format, not yet WAL. */
AeonStatus aeon_save_snapshot(const AeonDB *db, const char *path);
AeonStatus aeon_load_snapshot(AeonDB *db, const char *path);

#ifdef __cplusplus
}
#endif
#endif
