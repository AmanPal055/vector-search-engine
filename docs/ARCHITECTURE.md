# VectorForge architecture

VectorStore owns a flat array of float32 coordinates, parallel unsigned IDs and a membership set. Row i begins at i times the dimension. add validates dimensions, finite values and uniqueness, copying input so that adding a view of an existing row is safe. Views may expire on insertion. FlatIndex borrows the store, which must outlive it.

In src/flat_index.cpp search validates the query even on an empty store. A positive K returns min(K,N) hits. Squared L2 sums squared coordinate differences. Cosine distance subtracts the normalized dot product from one. Double accumulation limits rounding error. Zero vectors are valid for L2. Cosine rejects zero queries and any zero candidate.

The max-heap keeps the worst retained (distance, ID) pair at the root. A better candidate replaces it. Filling the result backwards restores ascending order. For A versus C the squared differences sum to 0.08 and cosine distance is 1 minus 4 divided by sqrt(17). Both rank C ahead of B.

For N rows of dimension D and H=min(K,N), scanning and extraction cost O(ND + N log(H+1)) time with O(H) result space. This exact ranking can later serve as the reference for evaluating a graph.

## Interview walkthrough

Trace K=2. After A and B the heap root is B with squared distance 2. C scores 0.08 and evicts B. Popping yields C then A, so the implementation writes from the end. Squaring preserves the order of nonnegative distances and saves a square root. Cosine ignores magnitude, so (10,0) ties A under cosine but scores 81 under squared L2.

## File guide

- `include/vectorforge/flat_index.hpp` declares the public types and operations.
- `src/flat_index.cpp` implements the library.
- `apps/vectorforge_cli.cpp` handles the demonstration and formatting.
- `examples/vectors.csv` records the small demonstration input.
- `tests/core.cpp` exercises both metrics, empty input, invalid K, K above size, ties at the cutoff, dimensions, duplicate IDs, nonfinite coordinates and zero norms.
- `tests/demo.cmake` compares the CLI with `tests/demo.out` and checks the exit code.
- `CMakeLists.txt` builds the library, CLI and tests separately. See benchmarks/ for future measurement requirements.
