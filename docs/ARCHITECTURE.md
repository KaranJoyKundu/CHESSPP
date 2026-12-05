# CHESS++ Architecture Notes

## System boundaries

CHESS++ is a local, terminal-based application for two human players. It does not include an engine opponent, network service, graphical desktop frontend or chess clock.

## Layered structure

```mermaid
flowchart TB
    subgraph Presentation
      T[Terminal]
      R[Renderer interface]
      CR[ConsoleRenderer]
      CR --> R
      T --> R
    end
    subgraph Application
      A[App]
      VS[ViewState / MenuInfo]
      O[OOPConceptLab]
      A --> VS
      A --> O
    end
    subgraph Domain
      G[Game]
      B[Board]
      P[ChessPiece]
      M[Move]
      G --> B
      B --> P
      B --> M
    end
    subgraph Persistence
      S[SaveManager]
      PGN[PgnImporter]
      SB[Scoreboard]
    end
    A --> R
    A --> G
    A --> S
    A --> PGN
    A --> SB
```

## Responsibilities

- `App`: menu loop, session orchestration, command dispatch, autosave and scoreboard synchronization.
- `Game`: game history, SAN/UCI entry, undo/redo, result state, draw handling and PGN output.
- `Board`: 64-square position, turn, castling rights, en-passant state, clocks, legal move generation, FEN and perft.
- `ChessPiece` and `Move`: compact value representations of pieces and moves.
- `Renderer` / `ConsoleRenderer`: abstract rendering contract and terminal implementation.
- `Terminal`: terminal setup, input and platform-related console operations.
- `SaveManager`: save/load and PGN export helpers.
- `PgnImporter`: PGN parsing and file loading.
- `Scoreboard`: persistent game results and ranking.
- `OOPConceptLab`: isolated teaching examples for OOP language features.

## Move validation flow

1. User input is interpreted as coordinate notation or SAN.
2. `Game` resolves the requested move against the board's legal move list.
3. `Board` generates pseudo-legal candidates for pieces belonging to the side to move.
4. Each candidate is applied to a copy of the board; candidates leaving the moving side's king in check are rejected.
5. The accepted move is committed by the game, history and result state are updated, and the application refreshes the display and autosave.

The copy-and-test strategy is simple and testable, but is not optimized for deep engine search.

## UML

See [`uml-class-diagram.pdf`](uml-class-diagram.pdf) for the supplied methods-focused class diagram. The original report also contains a fuller diagram and a layered architecture illustration.
