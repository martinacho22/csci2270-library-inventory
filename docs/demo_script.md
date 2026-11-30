# Demo and walkthrough (target 3-5 minutes)

This is an assistant-prepared technical outline. Explain it in your own words;
do not claim work or learning you did not personally do. Run from the repo root.

## 0:00-0:35 - Domain and dataset

The app models a small library's physical books. Each of the 30 CSV rows has a
unique ID, title, author, year, and availability. Data is fictional and generated
by AI for the demonstration. Show `data/books.csv`, including the quoted fields.
The goal is finding books and maintaining an accurate count of available copies.

## 0:35-1:35 - Normal functionality

Start `./build/library_inventory`. Enter:

```text
stats
find 1001
checkout 1001
find 1001
stats
return 1001
remove 1030
stats
```

Point out the status/count changes. Use `list` to show sorted IDs. The data lives
in memory; exporting is explicit and the source file remains unchanged.

## 1:35-2:25 - Boundary behavior and persistence

```text
find 9999
checkout 1001
checkout 1001
return 1001
return 1001
checkout abc
remove 1001 extra
export demo-saved.csv
export demo-saved.csv
quit
```

Use a fresh export filename if `demo-saved.csv` already exists. Demonstrate reload
with `./build/library_inventory demo-saved.csv`. Show that duplicate IDs reject
the entire file using `tests/fixtures/duplicate.csv`; show an empty library with
`tests/fixtures/empty.csv`. Invalid input reports errors without corrupting data.

## 2:25-3:10 - Data structure and code

Show `include/inventory.h` and `src/inventory.cpp`. `std::unordered_map<int, Book>`
is a standard-library hash table. ID lookup, insertion, deletion, and loan changes
are average O(1), worst O(n); copying book text adds its own cost. Listing copies
and sorts records: O(n log n). Availability counting scans records: O(n).
Explain that returning book copies protects the stored data from outside mutation.

## 3:10-4:00 - Tests and development history

Run `./build/library_tests --gtest_brief=1` and
`ctest --test-dir build --output-on-failure`. Show a duplicate-ID test, a
checkout-state test, and a CSV quoting test. Explain one expected failure per
test. Show actual Git commits with `git log --oneline` and the Linux portability
fix; feature commits were made as work progressed. The assistant made these
commits, not the student working unaided.

## Limits worth understanding

No borrower accounts or due dates. No interactive add/edit-title command (edit a
CSV copy and reload instead). Multiline CSV fields are rejected. Startup loading
is atomic; export is exclusive but disk failure can leave a partial NEW file.
Tests cannot prove every input or every filesystem failure is impossible.
