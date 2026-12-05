# CHESS++ — Terminal-Based Chess Management System

A two-player terminal chess application built in **C++17**, combining a legal-move chess engine with save/load, replay, notation support, a persistent scoreboard, and an executable Object-Oriented Programming concept lab.

![CHESS++ terminal gameplay](assets/chesspp-terminal-game.png)

*The image above is a screenshot of the application included in the project report.*

## Highlights

- **Chess rules:** legal move generation, check/checkmate, stalemate, castling, en passant, promotion, repetition and draw handling.
- **Move input:** coordinate notation (for example, `e2e4`) and Standard Algebraic Notation (for example, `Nf3`, `O-O`).
- **Game management:** undo/redo, autosave, named save slots, FEN positions, PGN import/export and replay of five bundled classic games.
- **Terminal UI:** boxed board, Unicode chess glyphs, colour rendering, move list, captured pieces and legal-move hints.
- **Scoreboard:** persistent results with 2 points per win and 1 per draw.
- **OOP Concept Lab:** executable examples covering constructors, copying, friends, operator overloading, inheritance, virtual inheritance and runtime polymorphism.
- **Tests:** perft reference-count checks and integration tests.

## Technology

| Area | Implementation |
|---|---|
| Language | C++17 |
| Build | CMake 3.16+ or g++ / MinGW-w64 |
| UI | Terminal with UTF-8 and ANSI colour support |
| Dependencies | No third-party libraries are declared by the project |
| Tests | CTest: `perft_test` and `integration_test` |

## Build and run

### Windows (MinGW-w64)

Install a C++17-capable MinGW-w64 toolchain and CMake, with `g++` available on `PATH`.

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
.\build\chesspp.exe
```

Alternatively, double-click `build.bat`, then run `build\chesspp.exe` (or use `run.bat`).

### Linux

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/chesspp
```

Run the application from the repository root so the bundled `data/games/`, `saves/` and `games/` paths resolve as expected. Use a UTF-8 terminal; Windows Terminal is recommended on Windows.

## Run tests

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

The test suite contains:

- `perft_test`: compares legal move-tree counts against reference positions, including the initial position, Kiwipete and positions 3–5.
- `integration_test`: exercises SAN input, PGN import/export, FEN validation, special moves, repetition, save/load and scoreboard behaviour.

**Verification performed for this repository package:** the project was configured and built with GCC 14.2.0 and CMake 3.31.6 on Linux; both CTest tests passed (2/2). A separate build with `-Wall -Wextra -Wpedantic` completed with zero compiler warnings. This does not constitute a Windows build or test.

## Main menu

| Option | Function |
|---|---|
| 1 | Start a new two-player game |
| 2 | Continue the autosaved game |
| 3 | Load a named save |
| 4 | Load a FEN position |
| 5 | Load a PGN game |
| 6 | Replay a bundled classic game |
| 7 | View scoreboard |
| 8 | Clear scoreboard (confirmation required) |
| 9 | Open the OOP Concept Lab |
| 10 | Quit |

Inside a game, enter `/help` for the command reference. Common commands include `/undo`, `/redo`, `/hint e2`, `/fen`, `/pgn`, `/save`, `/load`, `/draw`, `/resign` and `/perft 1..5`.

## Architecture

The application is separated into four conceptual layers:

1. **Presentation:** `Terminal`, abstract `Renderer` and `ConsoleRenderer` handle input and terminal output.
2. **Application:** `App`, `ViewState`, `MenuInfo` and `OOPConceptLab` coordinate menus, sessions and commands.
3. **Domain:** `Game`, `Board`, `ChessPiece` and `Move` represent game state and chess rules.
4. **Persistence:** `SaveManager`, `PgnImporter` and `Scoreboard` handle saved games, PGN parsing/export and results.

`App` coordinates the layers. The renderer is accessed through an abstract interface (`std::unique_ptr<Renderer>`), while the chess rules can be tested independently of the terminal. See [Architecture and design notes](docs/ARCHITECTURE.md) and the [UML class diagram](docs/uml-class-diagram.pdf).

## Repository layout

```text
.
├── assets/                 # Genuine application screenshot
├── data/
│   ├── games/              # Five bundled PGN games
│   └── sample_positions.txt
├── docs/                   # Architecture, testing and UML documentation
├── include/                # C++ headers
├── src/                    # Application and chess implementation
├── tests/                  # Perft and integration tests
├── saves/                  # Runtime save location (generated saves ignored)
├── games/                  # Runtime PGN export location
├── CMakeLists.txt
├── build.bat
├── run.bat
└── test.bat
```

## Known limitations

- Local two-human play only; there is no chess engine, network multiplayer or chess clock.
- A PGN file containing multiple games loads only the first game.
- FEN validation checks structural and legality constraints but cannot prove that a position is reachable from a legal game history.
- The current legality approach copies board state while testing candidate moves; it favours straightforward value semantics over search-engine performance.

## Learning material

The [OOP syllabus map](docs/OOP_SYLLABUS_MAP.md) maps course concepts to the implementation and the dedicated concept lab. The class diagram is available at [`docs/uml-class-diagram.pdf`](docs/uml-class-diagram.pdf).

## License

No license has been selected or included. Unless a license is added, GitHub viewers can read the repository but do not automatically receive permission to reuse, modify or redistribute the code.

## Author

**Karan Joy Kundu**
