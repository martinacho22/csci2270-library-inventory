# Verification evidence

`captured-runs.json` and the text files contain actual compiled-program output,
input commands, stderr, and exit codes. `tests.png`, `normal-session.png`, and
`boundary-session.png` are browser screenshots of HTML reports displaying those
captured outputs. They are not screenshots of an interactive Terminal window.
The environment did not permit GUI control of Terminal, so command-line tools
performed the runs and the browser displayed the resulting evidence.

All execution here was assistant-operated. No Fingerprint automation performed
this CS project. These artifacts do not claim Martin has already reviewed it.

`sanitizer-tests.txt` records the AddressSanitizer/UndefinedBehaviorSanitizer run.
`coverage.txt` reports LLVM coverage of the seven core modules from Google Tests;
it excludes `main.cpp`, the Google Test dependency, and integration-run coverage.
Counts and time measurements refer to the captured run, not a future guarantee.
