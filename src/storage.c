#include "aeon_internal.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AEON_SNAPSHOT_MAGIC "AEON001"
typedef struct {
    char magic[8];
    uint32_t format_version;
    uint64_t entity_count;
    uint64_t triple_count;
    uint64_t next_id;
    uint64_t db_version;
} SnapshotHeader;

AeonStatus aeon_save_snapshot(const AeonDB *db, const char *path) {
    if (!db || !path) return AEON_ERR_INVALID_ARGUMENT;
    FILE *f = fopen(path, "wb");
    if (!f) return AEON_ERR_IO;
    SnapshotHeader h = {{0}, 1, db->entity_count, db->graph.count,
                        db->next_entity_id, db->version};
    memcpy(h.magic, AEON_SNAPSHOT_MAGIC, 7);
    int ok = fwrite(&h, sizeof(h), 1, f) == 1;
    for (size_t i = 0; ok && i < db->entity_count; ++i) {
        uint32_t n = (uint32_t)strlen(db->entities[i].label);
        ok = fwrite(&db->entities[i].id, sizeof(AeonEntityId), 1, f) == 1 &&
             fwrite(&n, sizeof(n), 1, f) == 1 &&
             fwrite(db->entities[i].label, 1, n, f) == n;
    }
    if (ok && db->graph.count)
        ok = fwrite(db->graph.items, sizeof(AeonTriple), db->graph.count, f)
             == db->graph.count;
    if (fclose(f) != 0) ok = 0;
    return ok ? AEON_OK : AEON_ERR_IO;
}
AeonStatus aeon_load_snapshot(AeonDB *db, const char *path) {
    if (!db || !path) return AEON_ERR_INVALID_ARGUMENT;
    FILE *f = fopen(path, "rb");
    if (!f) return AEON_ERR_IO;
    SnapshotHeader h;
    if (fread(&h, sizeof(h), 1, f) != 1 ||
        memcmp(h.magic, AEON_SNAPSHOT_MAGIC, 7) != 0 ||
        h.format_version != 1 ||
        h.entity_count > SIZE_MAX / sizeof(AeonEntityRecord) ||
        h.triple_count > SIZE_MAX / sizeof(AeonTriple)) {
        fclose(f); return AEON_ERR_CORRUPT;
    }
    AeonDB *tmp = NULL;
    AeonStatus st = aeon_open(NULL, &tmp);
    if (st != AEON_OK) { fclose(f); return st; }
    for (uint64_t i = 0; i < h.entity_count; ++i) {
        AeonEntityId id; uint32_t n;
        if (fread(&id, sizeof(id), 1, f) != 1 ||
            fread(&n, sizeof(n), 1, f) != 1 || n > 16u * 1024u * 1024u) {
            st = AEON_ERR_CORRUPT; goto done;
        }
        char *label = (char *)malloc((size_t)n + 1);
        if (!label) { st = AEON_ERR_OUT_OF_MEMORY; goto done; }
        if (fread(label, 1, n, f) != n) { free(label); st = AEON_ERR_CORRUPT; goto done; }
        label[n] = '\0';
        st = aeon_reserve((void **)&tmp->entities, &tmp->entity_capacity,
                          tmp->entity_count + 1, sizeof(*tmp->entities));
        if (st != AEON_OK) { free(label); goto done; }
        tmp->entities[tmp->entity_count++] = (AeonEntityRecord){id, label};
    }
    for (uint64_t i = 0; i < h.triple_count; ++i) {
        AeonTriple t;
        if (fread(&t, sizeof(t), 1, f) != 1) { st = AEON_ERR_CORRUPT; goto done; }
        st = aeon_graph_append(&tmp->graph, t);
        if (st != AEON_OK) goto done;
    }
    tmp->next_entity_id = h.next_id;
    tmp->version = h.db_version;
    /* Replace target only after complete successful read. */
    for (size_t i = 0; i < db->entity_count; ++i) free(db->entities[i].label);
    free(db->entities); aeon_graph_destroy(&db->graph);
    db->entities = tmp->entities; db->entity_count = tmp->entity_count;
    db->entity_capacity = tmp->entity_capacity; db->graph = tmp->graph;
    db->next_entity_id = tmp->next_entity_id; db->version = tmp->version;
    tmp->entities = NULL; tmp->entity_count = tmp->entity_capacity = 0;
    tmp->graph.items = NULL; tmp->graph.count = tmp->graph.capacity = 0;
    st = AEON_OK;
done:
    fclose(f); aeon_close(tmp); return st;
}
