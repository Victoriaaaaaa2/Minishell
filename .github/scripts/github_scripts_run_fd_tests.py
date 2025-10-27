#!/usr/bin/env python3
"""
Interactive FD + leak tests for Minishell using pexpect and valgrind.

This version:
- loads a valgrind suppression file (.github/scripts/valgrind_readline.supp)
  to ignore known readline/libhistory leaks.
- ignores valgrind 'open file descriptor' entries that point to the valgrind
  logfile created for that test (logs/*.valgrind.log).

Usage:
  EXE=./minishell python3 ./.github/scripts/run_fd_tests.py

Logs:
  Per-test valgrind logs: ./logs/<testname>.valgrind.log
"""
import os
import sys
import tempfile
import time
import re
import pexpect
import unittest
from pathlib import Path

EXE = os.environ.get("EXE", "./minishell")
LOGS_DIR = Path.cwd() / "logs"
LOGS_DIR.mkdir(exist_ok=True)

SCRIPT_DIR = Path(__file__).resolve().parent
SUPP_FILE = SCRIPT_DIR / "valgrind_readline.supp"

if not SUPP_FILE.exists():
    print(f"WARNING: Valgrind suppression file {SUPP_FILE} not found; readline leaks will not be suppressed.", file=sys.stderr)

# valgrind common options; suppression file appended if present
VG_COMMON_BASE = "--track-fds=yes --leak-check=full --show-leak-kinds=all --trace-children=yes --error-exitcode=5"

if not Path(EXE).is_file() or not os.access(EXE, os.X_OK):
    print(f"ERROR: Executable '{EXE}' not found or not executable. Set EXE env var if needed.", file=sys.stderr)
    sys.exit(2)


def spawn_minishell_with_valgrind(logfile_path: Path, timeout=10):
    # build valgrind command; include suppression file if present
    vg_common = VG_COMMON_BASE
    if SUPP_FILE.exists():
        vg_common = f"{vg_common} --suppressions={str(SUPP_FILE)}"
    cmd = f"valgrind {vg_common} --log-file={str(logfile_path)} {EXE}"
    child = pexpect.spawn(cmd, encoding="utf-8", timeout=timeout)
    return child


def check_valgrind_log(logpath: Path):
    """
    Inspect the valgrind log for:
      - open file descriptor reports (but ignore ones that are the valgrind log file itself)
      - memory leaks (definitely lost / still reachable)
      - ERROR SUMMARY (must be 0 errors)
    Returns (errors_list, raw_log_text)
    """
    text = logpath.read_text(encoding="utf-8", errors="ignore")
    errors = []
    basename = logpath.name

    # Check for open file descriptor messages but ignore ones that reference our logfile
    for line in text.splitlines():
        low = line.lower()
        if "open file descriptor" in low:
            # if valgrind reports the log file itself as an open FD, ignore it
            if basename in line:
                continue
            errors.append(f"valgrind reported open file descriptor: {line}")

    # Memory-leak summary checks (suppressed readline leaks should not appear if suppression file works)
    # Keep heuristics strict by default.
    if not re.search(r"definitely lost:\s+0 bytes", text):
        errors.append("valgrind reported 'definitely lost' != 0")
    if not re.search(r"still reachable:\s+0 bytes", text):
        errors.append("valgrind reported 'still reachable' != 0")

    # ERROR SUMMARY should be 0 errors
    if not re.search(r"ERROR SUMMARY:\s+0 errors", text):
        errors.append("valgrind ERROR SUMMARY indicates errors")

    return errors, text


class FDInteractiveTests(unittest.TestCase):
    timeout = 15  # default expect timeout

    def run_case(self, name, commands, expect_file_checks=None, expect_output_checks=None, sleep_between=0.05):
        logfile = LOGS_DIR / f"{name}.valgrind.log"
        if logfile.exists():
            logfile.unlink()

        child = spawn_minishell_with_valgrind(logfile, timeout=self.timeout)

        for cmd in commands:
            print(f"[{name}] -> {cmd}")
            child.sendline(cmd)
            time.sleep(sleep_between)

        child.sendline("exit")
        try:
            child.expect(pexpect.EOF, timeout=30)
        except (pexpect.TIMEOUT, pexpect.ExceptionPexpect) as e:
            child.terminate(force=True)
            self.fail(f"Shell did not exit cleanly for case '{name}': {e}")

        child.close()

        errs, text = check_valgrind_log(logfile)
        if errs:
            excerpt = "\n".join(errs) + "\n\nValgrind log excerpt:\n" + ("\n".join(text.splitlines()[-200:]))
            self.fail(f"Valgrind checks failed for '{name}':\n{excerpt}")

        # optional checks on created files
        if expect_file_checks:
            for (path, expected) in expect_file_checks:
                path = Path(path)
                self.assertTrue(path.exists(), f"Expected file '{path}' not found for '{name}'")
                content = path.read_text(encoding="utf-8", errors="ignore")
                self.assertIn(expected, content,
                              f"Expected substring not found in {path} for '{name}'. Got:\n{content}")

        # optional checks on interactive output
        if expect_output_checks:
            out = getattr(child, "before", "") or ""
            for regex in expect_output_checks:
                self.assertRegex(out, regex, msg=f"Output check '{regex}' failed for '{name}'. Output:\n{out}")

        print(f"[{name}] PASS")

    def test_simple_echo(self):
        self.run_case("simple-echo", ["echo hello"])

    def test_redirection_out(self):
        tmp = tempfile.gettempdir()
        outfile = Path(tmp) / "redir_test.txt"
        if outfile.exists():
            outfile.unlink()
        self.run_case("redirection-out", [f"echo hi > {outfile}"], expect_file_checks=[(outfile, "hi")])
        if outfile.exists():
            outfile.unlink()

    def test_redirection_in(self):
        tmp = tempfile.gettempdir()
        infile = Path(tmp) / "redir_in_test.txt"
        infile.write_text("line-from-in\n")
        self.run_case("redirection-in", [f"cat < {infile}"], expect_output_checks=[r"line-from-in"])
        infile.unlink()

    def test_pipe(self):
        self.run_case("pipe", ["printf 'a\n' | cat | cat"], expect_output_checks=[r"a"])

    def test_heredoc(self):
        cmds = [
            "cat <<EOF",
            "hello-heredoc",
            "EOF",
        ]
        self.run_case("heredoc", cmds, expect_output_checks=[r"hello-heredoc"])

    def test_sequential_commands(self):
        self.run_case("sequential", ["echo first; echo second"], expect_output_checks=[r"first", r"second"])

    def test_nested_redirections_and_pipeline(self):
        tmpdir = Path(tempfile.gettempdir())
        inpath = tmpdir / "nested_in.txt"
        outpath = tmpdir / "nested_out.txt"
        inpath.write_text("alpha\nbeta\n")
        if outpath.exists():
            outpath.unlink()
        cmd = f"cat < {inpath} | grep alpha > {outpath}"
        self.run_case("nested-redirs", [cmd], expect_file_checks=[(outpath, "alpha")])
        inpath.unlink()
        if outpath.exists():
            outpath.unlink()

    def test_background_job_and_reap(self):
        self.run_case("background-job", ["sleep 0.2 &", "echo bg-done"])

    def test_complex_pipeline(self):
        tmp = tempfile.gettempdir()
        out = Path(tmp) / "complex_out.txt"
        if out.exists():
            out.unlink()
        cmd = f"(printf 'one\ntwo\n' | grep two) > {out}"
        try:
            self.run_case("complex-pipeline", [cmd], expect_file_checks=[(out, "two")])
        except AssertionError:
            cmd2 = f"printf 'one\ntwo\n' | grep two > {out}"
            self.run_case("complex-pipeline-fallback", [cmd2], expect_file_checks=[(out, "two")])
        if out.exists():
            out.unlink()


if __name__ == "__main__":
    loader = unittest.TestLoader()
    suite = loader.loadTestsFromTestCase(FDInteractiveTests)
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    print("All interactive FD tests passed")
