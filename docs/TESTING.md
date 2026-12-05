# Build and Test Record

## Commands

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

## Observed verification in the preparation environment

| Check | Result | Environment / evidence |
|---|---|---|
| CMake configure | Passed | CMake 3.31.6, Linux |
| Application build | Passed | GCC 14.2.0, C++17 |
| `chesspp_perft` | Passed | CTest |
| `chesspp_integration` | Passed | CTest |
| Warning-enabled build | Passed | `-Wall -Wextra -Wpedantic`; zero warnings |

CTest result: **2/2 tests passed**.

## Coverage represented by the supplied tests

- Perft reference counts for the initial chess position, Kiwipete and positions 3–5.
- FEN round-trip and invalid FEN rejection.
- SAN input and disambiguation.
- PGN parsing and export round-trip.
- Castling, en passant and promotion.
- Threefold repetition and checkmate detection.
- Undo/redo, save/load and scoreboard accounting.

## Not verified in this environment

- Windows / MinGW-w64 compilation and batch-file execution.
- Manual interactive testing on a Windows terminal.
- Sanitizers, fuzzing, static-analysis tools and cross-platform terminal behaviour.
