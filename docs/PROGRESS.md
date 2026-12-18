# VectorForge progress

## 18 December 2026 — V0

Rank fixed-size float vectors by squared Euclidean or cosine distance with exact top-K search.

Tests passed for both metrics, empty input, invalid K, K above size, ties at the cutoff, dimensions, duplicate IDs, nonfinite coordinates and zero norms.

### Verification

Windows x64, MSVC 19.52.37032, CMake 4.3.1 and Ninja Multi-Config. Both core and demo passed in Debug and Release (2/2 per configuration). The standalone CLI matched tests/demo.out in both builds. Run in a Visual Studio developer shell with Ninja on PATH.

```powershell
cmake -S . -B build-day1 -G "Ninja Multi-Config"
cmake --build build-day1 --config Debug
ctest --test-dir build-day1 -C Debug --output-on-failure
.\build-day1\Debug\vectorforge_cli.exe
```

No file loading, approximate graph, embedding generation, persistence or text ranking.

Next milestone V1 — Round-trip validated vector data, add query input and compare heap results with full sorting.

Repeat the build, test and demo commands with Release in place of Debug.

### Interview practice

- Why does the worst hit sit at the root?
- When do the two distances disagree?
- Why validate a zero query before scanning?
