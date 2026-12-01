# NBA Player Statistics Manager

CSCI 2270 C++ design project modeled on the supplied completed Pokédex example.

## Data

`data/nba_players.csv` contains 36 fictional demonstration records using real player names. The statistics are synthetic and are not official NBA season data.

## Structure

- `code_1/code.hpp`: NBAPlayer struct, binary search tree interface, CSV declarations
- `code_1/code.cpp`: binary search tree, display, and CSV implementations
- `app_1/main_1.cpp`: menu-driven program
- `tests/test.cpp`: Google Test suite
- `docs/`: specifications and student-completion templates

## Build on macOS

Install CMake and Google Test with `brew install cmake googletest`.

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix googletest)"
cmake --build build
./build/nba_app data/nba_players.csv
ctest --test-dir build --output-on-failure
./build/nba_tests
```

If Google Test is not installed, build the application only:

```bash
cmake -S . -B build -DBUILD_TESTING=OFF
cmake --build build
./build/nba_app data/nba_players.csv
```

## Operations

The menu looks up a player by ID, moves to the next or previous ID, displays all players, and computes average points per game. Duplicate IDs and invalid records are rejected. Invalid CSV rows are skipped. This matches the supplied example's basic design, with an NBA-specific average computation added.

## Complexity

A binary search tree has O(h) expected lookup/insert for tree height h; an unbalanced tree can degrade to O(n). In-order traversal is O(n). Average points calculation is O(n).

## Submission checklist

Run and capture Google Test results, show application output, review all generated code, make authentic incremental Git commits, complete the personal reflection, include selected actual AI chat excerpts, and record the 3-5 minute video demo.
