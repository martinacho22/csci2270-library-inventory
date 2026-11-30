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

Implementation and usage examples are added with the corresponding features.
