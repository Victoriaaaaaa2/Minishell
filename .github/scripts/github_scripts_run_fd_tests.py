#!/usr/bin/env python3
"""
Interactive FD + leak tests for Minishell using pexpect and valgrind.

Usage:
  EXE=./minishell python3 ./.github/scripts/run_fd_tests.py

Notes:
- Set EXE env var if your built binary has a different path/name.
- Logs are written to ./logs/<testname>.valgrind.log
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

VG_COMMON = "--track-fds=yes --leak-check=full --show-leak-kinds=all --trace-children=yes --error-exitcode=5"

if not Path(EXE).is_file() or not os.access(EXE, os.X_OK):
    print(f"ERROR: Executable '{EXE}' not found or not executable. Set EXE env var if needed.", file=sys.stderr)
    sys.exit(2)


def spawn_minishell_with_valgrind(logfile_path: Path, timeout=10):
    cmd = f"valgrind {VG_COMMON} --log-file={str(logfile_path)} {EXE}"
    child = pexpect.spawn(cmd, encoding="utf-8", timeout=timeout)
    return child


def check_valgrind_log(logpath: Path):
    text = logpath.read_text(encoding="utf-8", errors="ignore")
    errors = []
    # heuristic: valgrind prints "Open file descriptor" lines
    if re.search(r"Open file descriptor|open file descriptor", text, re.IGNORECASE):
        errors.append("valgrind reported open file descriptors")
    if not re.search(r"definitely lost:\s+0 bytes", text):
        errors.append("valgrind reported 'definitely lost' != 0")
    if not re.search(r"still reachable:\s+0 bytes", text):
        errors.append("valgrind reported 'still reachable' != 0")
    if not re.search(r"ERROR SUMMARY:\s+0 errors", text):
        errors.append("valgrind ERROR SUMMARY indicates errors")
    return errors, text


class FDInteractiveTests(unittest.TestCase):
    timeout = 15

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

        if expect_file_checks:
            for (path, expected) in expect_file_checks:
                path = Path(path)
                self.assertTrue(path.exists(), f"Expected file '{path}' not found for '{name}'")
                content = path.read_text(encoding="utf-8", errors="ignore")
                self.assertIn(expected, content,
                              f"Expected substring not found in {path} for '{name}'. Got:\n{content}")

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