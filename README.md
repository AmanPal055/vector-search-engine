# VectorForge

Rank fixed-size float vectors by squared Euclidean or cosine distance with exact top-K search.

Educational C++20 project. V0 passed the core and CLI tests in Debug and Release on Windows with MSVC.

## Build and test

Use CMake 3.20 or newer and a C++20 compiler. Run from this repository.

```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

## Demo

The demo embeds A=(1,0), B=(0,1), C=(0.8,0.2) with IDs 1, 2, 3. It queries A with K=2. The CSV documents the fixture. Smaller distances win, with ascending ID breaking ties.

```text
id,label,x,y
1,A,1,0
2,B,0,1
3,C,0.8,0.2
```

PowerShell with a Visual Studio generator

```powershell
.\build\Debug\vectorforge_cli.exe
```

With a single-configuration generator use `build/vectorforge_cli`. On Windows use the .exe suffix.

Verified demo output

```text
Squared L2
A 0.000000
C 0.080000
Cosine distance
A 0.000000
C 0.029857
```

## Scope

No file loading, approximate graph, embedding generation, persistence or text ranking.

Read the [architecture](docs/ARCHITECTURE.md), [milestones](docs/ROADMAP.md) and [verification log](docs/PROGRESS.md).
