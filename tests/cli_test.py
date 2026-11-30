"""Black-box checks against the compiled executable, not a mock console."""
import pathlib
import subprocess
import sys
import tempfile
import unittest

APP = pathlib.Path(sys.argv.pop(1)).resolve()
ROOT = pathlib.Path(__file__).resolve().parents[1]


def run_app(commands="quit\n", *arguments):
    return subprocess.run([str(APP), *map(str, arguments)], input=commands,
                          text=True, capture_output=True, cwd=ROOT, timeout=10)


class ApplicationTest(unittest.TestCase):
    def test_supplied_dataset_has_thirty_books(self):
        result = run_app("stats\nquit\n")
        self.assertIn("Total: 30 | Available: 24 | Checked out: 6", result.stdout)

    def test_normal_session_exits_successfully(self):
        self.assertEqual(run_app().returncode, 0)

    def test_missing_file_exits_unsuccessfully(self):
        self.assertNotEqual(run_app("", "tests/fixtures/not-present.csv").returncode, 0)

    def test_missing_file_has_readable_error(self):
        self.assertIn("Cannot open input file", run_app("", "tests/fixtures/not-present.csv").stderr)

    def test_duplicate_file_does_not_start_console(self):
        result = run_app("", "tests/fixtures/duplicate.csv")
        self.assertNotIn("books loaded", result.stdout)

    def test_duplicate_file_identifies_bad_line(self):
        result = run_app("", "tests/fixtures/duplicate.csv")
        self.assertIn("Line 3: Duplicate book ID", result.stderr)

    def test_invalid_availability_is_rejected(self):
        result = run_app("", "tests/fixtures/invalid.csv")
        self.assertIn("Availability must be true or false", result.stderr)

    def test_empty_library_is_usable(self):
        result = run_app("list\nstats\nquit\n", "tests/fixtures/empty.csv")
        self.assertIn("Total: 0 | Available: 0 | Checked out: 0", result.stdout)

    def test_help_does_not_require_dataset(self):
        self.assertIn("Usage: library_inventory", run_app("", "--help").stdout)

    def test_extra_arguments_are_rejected(self):
        self.assertNotEqual(run_app("", "one.csv", "two.csv").returncode, 0)

    def test_end_of_input_exits_successfully(self):
        self.assertEqual(run_app("").returncode, 0)

    def test_export_preserves_mutations(self):
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "saved books.csv"
            run_app(f"checkout 1001\nremove 1002\nexport {path}\nquit\n")
            result = run_app("stats\nquit\n", path)
            self.assertIn("Total: 29 | Available: 22 | Checked out: 7", result.stdout)

    def test_export_cannot_overwrite_input(self):
        original = (ROOT / "data/books.csv").read_bytes()
        run_app("remove 1001\nexport data/books.csv\nquit\n")
        self.assertEqual((ROOT / "data/books.csv").read_bytes(), original)


if __name__ == "__main__":
    unittest.main()
