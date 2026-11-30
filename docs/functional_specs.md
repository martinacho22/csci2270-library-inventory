# Library Inventory - Functional Specifications

## Goal and learning objective
Build a C++ console application for a small library to locate books, track loans,
and report availability. Study how a hash table supports ID-based operations and
how focused tests check AI-assisted implementation decisions.

## Users and data
Each CSV row represents one physical book: positive integer ID, title, author,
publication year (1-9999), and availability (`true` or `false`). The supplied
30-row dataset is fictional and AI-generated. Different copies may share a
title but must have different IDs.

## Features
- Load a CSV file supplied on the command line; use `data/books.csv` by default.
- List all books in ascending ID order and find a book by its unique ID.
- Check out an available book or return a checked-out book.
- Remove a book by ID and show total, available, and checked-out counts.
- Export the current inventory to a NEW CSV path for use in a later session.
- Show concise help, clear outcomes, and a clean exit on `quit` or end of input.

## Boundaries
- Reject duplicate IDs; do not silently replace an existing book.
- Reject malformed CSV, invalid IDs/years/availability, and blank titles/authors.
- Quoted commas and escaped double quotes are supported; multiline fields are not.
- Missing IDs, repeated checkouts/returns, and bad commands leave data unchanged.
- A header-only CSV is a valid empty library; a missing/wrong header is an error.
- Loading is all-or-nothing. Any invalid row prevents the application from starting.
- Changes are in memory until exported; never overwrite the input dataset.
- No accounts, network service, borrower identity, or overdue-date tracking.
