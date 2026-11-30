# Library Inventory

A C++17 console application for CSCI 2270's AI Supported Design Project.
See `docs/functional_specs.md` and `docs/technical_specs.md` for the design.

## Authorship
Built with OpenAI Codex assistance at Martin's request. AI-generated code and
data must be reviewed and understood by the student. The personal reflection
is intentionally reserved for Martin; it is not supplied by the assistant.

## Build
Requires a C++17 compiler and CMake 3.20 or later. Google Test is fetched from
the fixed revision in `CMakeLists.txt` on first configuration (internet needed).

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j 4
ctest --test-dir build --output-on-failure
```

Python 3 is also needed for the executable integration tests. On macOS, install
build tools with `brew install cmake ninja` and Apple's Command Line Tools. On
Ubuntu, install `build-essential cmake python3`. No third-party runtime libraries
are needed by the application itself.

## Run

Run from the repository root so the default dataset path resolves:

```sh
./build/library_inventory
./build/library_inventory path/to/another.csv
./build/library_inventory --help
```

Example session (type each command at the `>` prompt):

```text
stats
find 1001
checkout 1001
checkout 1001
return 1001
remove 1030
export saved-library.csv
quit
```

The second checkout is rejected. Export refuses to overwrite any existing path,
including the input file or a symbolic link. Use a new name each time. Load your
saved file with `./build/library_inventory saved-library.csv`. Changes that have
not been exported are discarded on exit. Export paths may contain spaces; enter
the path directly after `export` without shell-style quotes. Command names are
lowercase. ID commands take exactly one positive integer.

The sample dataset has 30 fictional records (24 available, 6 checked out).
`data/README.md` documents provenance. The CSV header and fields are described in
`docs/functional_specs.md`. Malformed files fail before the interactive session
starts; errors identify the row when possible. A header-only file is valid.

## Verify

```sh
ctest --test-dir build --output-on-failure
./build/library_tests --gtest_brief=1
python3 tests/cli_test.py ./build/library_inventory
cmake -S . -B build-sanitize -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
cmake --build build-sanitize -j 4
ctest --test-dir build-sanitize --output-on-failure
```

`ctest` includes the Google Tests plus one integration entry containing 13 Python
checks against the actual executable. These are not 13 additional Google Tests.
GitHub Actions builds/tests with sanitizers on Ubuntu and macOS. See
`docs/verification.md` for observed results and limits, and `tests/evidence/` for
captured output/screenshots. To build the app without downloading Google Test:

```sh
cmake -S . -B build-app -DBUILD_TESTING=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build-app -j 4
./build-app/library_inventory
```

## Code map

| File | Responsibility |
| --- | --- |
| `book.cpp` | Validate one physical book's fields |
| `inventory.cpp` | Own the hash table and enforce loan/ID rules |
| `csv.cpp` | Parse quoted fields; load or serialize a whole inventory |
| `number.cpp` | Parse a complete positive integer without overflow |
| `files.cpp` | Open input and exclusively create exports |
| `display.cpp` | Format human-readable output |
| `console.cpp` | Dispatch commands and recover from input errors |
| `main.cpp` | Select input, start the console, report fatal startup errors |

## Review and submission

See `docs/student_checklist.md` and `docs/demo_script.md`. The assistant-authored
walkthrough is study material, not a claim that Martin has already reviewed it.
`docs/reflection_prompts.md` contains prompts only; the required personal reflection
is still Martin's responsibility. The selected chat is an actual excerpt, not an
invented design conversation. The private personal repository is a backup while
the instructor-provided repository remains inaccessible; instructors do not
automatically have access to the backup.
