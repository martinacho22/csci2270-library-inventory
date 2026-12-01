# Verification and honest completion status

## Proven

- C++17 application loads the supplied 30-row CSV, locates books, updates loan
  state, deletes records, computes counts, exports a new file, and reloads it.
- 114 Google Tests pass. Thirteen additional Python checks run the compiled
  executable. CTest reports 115 entries because those 13 checks share one entry.
- Debug and Release builds pass locally. Warnings are treated as errors.
- AddressSanitizer and UndefinedBehaviorSanitizer test runs pass locally and in
  GitHub Actions on Ubuntu and macOS. The final source-refactor CI run is:
  https://github.com/martinacho22/csci2270-library-inventory/actions/runs/46495515473
- Functional specs, technical specs, and selected chat each render to one page.
- Actual feature commits were made during development.
  Initial commits remained local while course access failed; later commits were
  pushed as they were made to the private backup. Some adapter/UI commits group
  related helper functions; this is not a claim of one function per every commit.

## Deliberate scope and limitations

- Uses the C++ standard library's hash table; does not implement hashing from scratch.
- No borrower accounts, overdue dates, interactive insertion, or title/author editing.
- CSV supports quoted commas and doubled quotes, but not multiline fields or a
  byte-order mark. The five-column header and lowercase boolean tokens are strict.
- Mutations stay in memory until export. Exclusive export cannot replace an existing
  path; a disk/write/close failure may leave a partial newly created file.
- Disk-full and delayed close-failure paths are handled but not fault-injected in
  the tests. Windows has not been tested. Coverage is evidence, not proof of no bugs.
- The current walkthrough uses a 4:50 recording of actual terminal execution,
  including application commands and tests. It supersedes the earlier 4:20 video.
  Martin reports that he has finished recording his narration; the finished
  narrated file and its hosted link have not yet been verified.

## Still required for an honest complete submission

- Martin's review, own reflection, and interview explanations/self-assessment.
- Instructor repository access: invitation accepted, but API and clone returned
  404. Work is safely stored in the private personal backup; grader access is not
  implied. The course repository has not received these commits.
- Verify repository/video links are accessible to graders, finish the links PDF,
  upload to Gradescope, and verify the receipt. No Gradescope submission was made.
- Exact project-interview appointment and numeric late penalty remain unverified.

## Attribution

I used AI to help write and test the code. Shell tools, GitHub CLI, and browser
access were used during the work. Fingerprint did not autonomously build, run,
or submit this project. The personal reflection and interview responses remain
student work. Existing Fingerprint workspace edits were preserved.
