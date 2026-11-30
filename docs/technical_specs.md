# Library Inventory - Technical Specifications

## Design
C++17 with `std::unordered_map<int, Book>` stores books by unique ID. Hash lookup
fits the main operations without requiring title order. A `Book` is a small value
type; the inventory owns its records and exposes copies rather than pointers.
CSV input/output, inventory rules, and console interaction are separate modules.

## Complexity
For n books, find/insert/checkout/return/delete are average O(1), worst O(n) due to
hash collisions; text copying also costs the record's text length. Listing and
export copy records and sort IDs: O(n log n) time, O(n) extra records. Counting
availability is O(n). Loading is expected O(n), worst O(n^2), plus input length.
The table uses O(n) records plus their text. This is a standard-library hash table,
not a claim to have implemented the hash table itself.

## Implementation rules
Use small, single-purpose functions and tests (under 10 nonblank body lines),
descriptive names, const where appropriate, and comments explaining decisions.
Use RAII and value types; no owning raw pointers. Keep failed operations
non-destructive. Store actual incremental function-and-test commits.

## Verification
Google Test covers inventory invariants, strict CSV parsing, round trips, and
console interactions. CMake builds with compiler warnings treated as errors.
Run AddressSanitizer/UndefinedBehaviorSanitizer and exercise the real executable.
Keep test/output evidence in `tests/evidence/`. Build app without tests offline
with `-DBUILD_TESTING=OFF`; first test configuration downloads pinned Google Test.

## Scope and authorship
This implementation is AI-assisted. Martin must review the design, tests, and
code before the interview, and write the personal reflection himself. Commits
record actual work as it happens; they do not imply independent student authorship.
