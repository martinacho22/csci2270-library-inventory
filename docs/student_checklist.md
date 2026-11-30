# What Martin still needs to do

## Before submission

1. Review the project with the assistant. Run the commands in `demo_script.md` and
   explain the hash table, duplicate handling, loan-state changes, and CSV tests.
   Be candid about the assistant's role in implementation and verification.
2. Write your own `docs/reflection.md` (half a page maximum). The assistant has
   supplied prompts but has not written a personal reflection for you.
3. Review the assistant-prepared demo. A personally narrated recording is the
   strongest way to show your understanding; the prepared demo is labeled as
   assistant-produced and must not be presented as your live explanation.
4. Resolve access to the instructor repository, then push the existing history
   without overwriting any instructor files. Course repository:
   https://github.com/cu-csci-2270-fall-2026/project-martinacho22
   The invitation was accepted through GitHub, but authenticated reads/cloning
   still returned 404. Do not assume the private backup is visible to your TA.
5. Put a grader-accessible repository link and video link into the submission PDF.
   Upload that PDF to Gradescope and verify the receipt. The draft packet is not
   proof of submission. The verified late acceptance cutoff is Nov 30, 2026,
   7:00 PM Mountain; no specific late percentage deduction was verified.
6. Confirm your project interview appointment for the last week of classes.

## Suggested review (about 30-45 minutes, estimate)

- 5 minutes: run `help`, `list`, `find`, and `stats`.
- 10 minutes: read `inventory.cpp`; explain average versus worst-case costs.
- 10 minutes: run checkout/return/remove/export, then reload the exported file.
- 10 minutes: inspect three tests, change an expectation locally to see it fail,
  restore it, and explain why the test is meaningful. Do not commit a failing test.
- 5-10 minutes: inspect the real commit history and draft your own reflection.

## Interview questions to practice

- What is one row, and why is its ID a better key than its title?
- Why is `unordered_map` average O(1), and when can operations degrade to O(n)?
- Why does listing cost O(n log n) even though lookup is average O(1)?
- What changes after a failed second checkout? Why?
- How does a malformed row avoid leaving a partially loaded library?
- Why are CSV quotes doubled, and what inputs are explicitly unsupported?
- Which behavior does a chosen test check? Which failure would it catch?
- What did AI implement, what did you review, and what would you improve next?

The official interview worksheet asks you to self-assess specification,
decomposition, and verification as Beginning / Developing / Solid. Choose your
own ratings after reviewing; the assistant cannot truthfully choose them for you.
