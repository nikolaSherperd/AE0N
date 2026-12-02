#ifndef AEON_DISTRIBUTED_H
#define AEON_DISTRIBUTED_H
#include "aeon_types.h"

/*
 * Distributed ABI boundary reserved for the cluster layer.
 * Partition ownership, RPC, replication and consensus are intentionally
 * not represented as working features in AEON 0.1.
 */
typedef struct {
    uint32_t node_id;
    uint32_t shard_count;
    uint64_t cluster_epoch;
} AeonClusterDescriptor;

#endif
