# AEON (Adaptive Engine for Ontological Networks)

AEON is a C17 research implementation of a hybrid ontological database and
knowledge-computation runtime.

---

## Status: 0.1 foundation

Implemented:
- C API and opaque database handle
- 64-bit entity IDs and triple representation
- Dynamic in-memory entity/triple storage
- Outgoing relationship scan
- Portable snapshot save/load
- Arena allocator
- Optional OpenMP parallel-for abstraction
- Starter transitive-closure routine

Not yet implemented:
- Indexed billion-scale storage / CSR compaction
- Full AEONQL parser and planner
- Production Datalog engine and provenance
- Vector ANN index and embedding pipeline
- WAL, MVCC and crash-safe atomic snapshots
- GPU kernels
- Distributed sharding, replication, Raft and RPC<t_€ý>hlua require"cmp.utils.feedkeys".run(1)
Ã½:
- Authentication, authorization and encryption

Do not use this prototype as a production database or for durable critical data.
The snapshot format is a native starter format and is not yet portable across
all CPU architectures or compiler ABIs.

---

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/aeon_demo
```

OpenMP is optional. If unavailable, the parallel abstraction runs serially.

---

## Initial data model

A relationship is a triple:

`(subject: uint64, predicate: uint32, object: uint64)`

Entity IDs are currently monotonically allocated per database instance.
A distributed release must replace this with globally unique or
partition-encoded identifiers and explicit ID allocation rules.

---

## Scale-up plan

1. Add sorted SPO/POS/OSP indexes and immutable graph segments.
2. Add WAL + MVCC before concurrent write support.
3. Implement AEONQL parsing, logical planning and cost-based optimisation.
4. Implement semi-naive Datalog evaluation and pro<t_€ý>hlua require"cmp.utils.feedkeys".run(2)
Ã¼venance.
5. Add vector storage and ANN indexes.
6. Add GPU execution behind a backend interface.
iiii7. Add partition maps, RPC, replication and consensus.
8. Validate with workload-specific benchmarks and fault injection.

---

## Design constraints

- Keep CPU execution as the correctness reference.
- GPU execution is optional and workload-selective.
- Distinguish asserted facts, derived facts and similarity results.
- Cache entries must carry snapshot/version dependencies.
- Distributed consistency must be explicit per operation.
