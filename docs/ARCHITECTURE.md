# AEON architecture decisions

## Product target

A general-purpose, distributed ontological knowledge engine targeting
billions of entities and relationships, hybrid symbolic/neural reasoning,
heterogeneous CPU/GPU compute, and a native query language (AEONQL).

## Release boundary

AEON 0.1 is a single-process correctness-first foundation. It is not yet
distributed, GPU accelerated, thread-safe for concurrent writes, or suitable
for production durability.

## Architectural decisions

1. C17 baseline; C23 features may be adopted behind feature checks.
2. 64-bit entity identifiers and 32-bit predicate identifiers.
3. Triple model as the ingestion representation; compact sorted/CSR segments
   are the planned read-optimised representation.
4. CPU is the reference execution backend. GPU is an optional accelerator.
5. Symbolic inference and neural retrieval are separate subsystems.
6. Similarity is not logical entailment.
7. WAL + MVCC precede production concurrent writes.
8. Sharding and replication are explicit distributed-layer responsibilities.
9. Every cached result must be tied to a data snapshot and dependencies.
10. Query planning must account for cardinality, selectivity, locality and
    communication cost.

## Billion-scale considerations

At 24 bytes per triple, one billion triples require approximately 24 GB for
the raw triple array alone, before indexes, allocator overhead, replicas,
metadata and derived facts. Three full copies require at least 72 GB of raw
triple payload. Actual deployment sizing must include indexes, working sets,
replication and recovery headroom.

Use partitioned immutable segments, compact integer IDs, dictionary encoding,
selective indexes, NUMA-aware memory placement and workload-aware partitioning.
Do not assume that all data fits in RAM.

## Heterogeneous compute

Define backend-neutral operators and retain a CPU implementation for every
operation. Offload large, regular, batch-oriented vector or columnar workloads
to GPUs only when transfer and launch overhead are amortised. Avoid GPU
dependence for pointer-heavy graph traversals unless benchmarks justify it.

## Distributed correctness

Metadata and membership changes require a consensus-backed control plane.
Data replication and transaction semantics must be specified independently.
Use snapshot reads, idempotent RPCs, bounded retries and explicit consistency
levels. A distributed transaction protocol is not part of 0.1.
