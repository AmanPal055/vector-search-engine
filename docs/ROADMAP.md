# VectorForge milestones

V0 passed both CTest targets in Debug and Release. All later milestones are planned.

| ID | Scope | Acceptance test |
|---|---|---|
| V0 | Flat store, L2/cosine, exact top-K | Deterministic demo and correctness tests |
| V1 | CSV/binary IO, query CLI, benchmark data | Round-trip with validation; compare heap to full sorting |
| V2 | Single-layer proximity graph / navigable graph prototype | Graph invariants, deterministic seeded tests, approximate vs exact recall |
| V3 | HNSW multilayer index | Layers, entry point, degree bounds and search tuning; measure recall/latency |
| V4 | Index persistence and metadata | Reload and compare query results; reject corrupt index files |
| V5 | BM25 inverted index and hybrid ranking | Known text examples; evaluate lexical, semantic and hybrid search |
| V6 | Performance tuning, optional parallel reads, experimental report | Reproducible parameter study; no concurrency claims before race tests |
