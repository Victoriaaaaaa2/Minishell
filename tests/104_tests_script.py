import subprocess
import time
import os
import signal
import psutil
import pytest
import logging
import sys
from datetime import datetime
from typing import List, Tuple

# Global log file variable
LOG_FILE = None

def setup_logging():
    """Setup logging configuration"""
    global LOG_FILE
    LOG_FILE = f"fd_test_{datetime.now().strftime('%Y%m%d_%H%M%S')}.log"

    # Remove any existing handlers
    for handler in logging.root.handlers[:]:
        logging.root.removeHandler(handler)

    # Create formatter
    formatter = logging.Formatter('%(asctime)s - %(levelname)s - %(message)s')

    # File handler
    file_handler = logging.FileHandler(LOG_FILE, mode='w')
    file_handler.setLevel(logging.DEBUG)
    file_handler.setFormatter(formatter)

    # Console handler
    console_handler = logging.StreamHandler(sys.stdout)
    console_handler.setLevel(logging.INFO)
    console_handler.setFormatter(formatter)

    # Configure root logger
    logging.root.setLevel(logging.DEBUG)
    logging.root.addHandler(file_handler)
    logging.root.addHandler(console_handler)

    # Test the logging
    logging.info(f"Logging initialized. Log file: {LOG_FILE}")
    logging.debug("Debug logging is working")

    return LOG_FILE

class MinishellTester:
    def __init__(self, minishell_path: str = "./minishell"):
        self.minishell_path = minishell_path
        self.process = None
        self.logger = logging.getLogger(self.__class__.__name__)

    def start_minishell(self):
        """Start minishell process"""
        self.logger.info(f"Starting minishell: {self.minishell_path}")

        # Check if minishell exists
        if not os.path.exists(self.minishell_path):
            self.logger.error(f"Minishell binary not found: {self.minishell_path}")
            raise FileNotFoundError(f"Minishell binary not found: {self.minishell_path}")

        try:
            self.process = subprocess.Popen(
                [self.minishell_path],
                stdin=subprocess.PIPE,
                stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,
                text=True,
                preexec_fn=os.setsid
            )
            time.sleep(0.2)  # Give more time to start

            if self.process.poll() is not None:
                stdout, stderr = self.process.communicate()
                self.logger.error(f"Minishell failed to start. Exit code: {self.process.returncode}")
                self.logger.error(f"Stdout: {stdout}")
                self.logger.error(f"Stderr: {stderr}")
                raise RuntimeError("Minishell failed to start")

            self.logger.info(f"Minishell started successfully with PID: {self.process.pid}")

        except Exception as e:
            self.logger.error(f"Failed to start minishell: {e}")
            raise

    def send_command_no_wait(self, command: str):
        """Send command without waiting for response"""
        if not self.process:
            raise RuntimeError("Minishell not started")

        self.logger.info(f"Sending command: '{command}'")

        try:
            self.process.stdin.write(f"{command}\n")
            self.process.stdin.flush()
            time.sleep(0.1)
            self.logger.debug(f"Command sent successfully: '{command}'")
        except Exception as e:
            self.logger.error(f"Failed to send command '{command}': {e}")
            raise

    def get_detailed_fd_info(self) -> dict:
        """Get detailed FD information"""
        if not self.process:
            self.logger.warning("No process to get FD info from")
            return {}

        try:
            proc = psutil.Process(self.process.pid)

            # Get file descriptors
            try:
                open_files = proc.open_files()
                connections = proc.connections()
                num_fds = proc.num_fds() if hasattr(proc, 'num_fds') else len(open_files)
            except (psutil.AccessDenied, AttributeError):
                open_files = []
                connections = []
                num_fds = 0

            fd_info = {
                'pid': self.process.pid,
                'open_files': len(open_files),
                'connections': len(connections),
                'num_fds': num_fds,
                'memory_info': proc.memory_info()._asdict(),
                'status': proc.status(),
                'is_running': proc.is_running()
            }

            self.logger.debug(f"FD info for PID {self.process.pid}: {fd_info}")
            return fd_info

        except (psutil.NoSuchProcess, psutil.AccessDenied) as e:
            self.logger.warning(f"Could not get detailed FD info for PID {self.process.pid}: {e}")
            return {'error': str(e)}

    def get_child_processes(self) -> List[dict]:
        """Get information about child processes"""
        if not self.process:
            return []

        try:
            proc = psutil.Process(self.process.pid)
            children_info = []

            for child in proc.children(recursive=True):
                try:
                    child_info = {
                        'pid': child.pid,
                        'status': child.status(),
                        'cmdline': ' '.join(child.cmdline()),
                        'create_time': child.create_time()
                    }
                    children_info.append(child_info)
                except (psutil.NoSuchProcess, psutil.AccessDenied):
                    continue

            if children_info:
                self.logger.warning(f"Found {len(children_info)} child processes: {children_info}")
            else:
                self.logger.debug("No child processes found")

            return children_info

        except (psutil.NoSuchProcess, psutil.AccessDenied) as e:
            self.logger.warning(f"Could not get children for PID {self.process.pid}: {e}")
            return []

    def log_system_state(self, context: str):
        """Log current system state"""
        self.logger.info(f"=== System State: {context} ===")

        if not self.process:
            self.logger.warning("No minishell process to examine")
            return

        fd_info = self.get_detailed_fd_info()
        children = self.get_child_processes()

        self.logger.info(f"Minishell PID: {self.process.pid}")
        self.logger.info(f"Process status: {fd_info.get('status', 'unknown')}")
        self.logger.info(f"Is running: {fd_info.get('is_running', 'unknown')}")
        self.logger.info(f"FD count: {fd_info.get('num_fds', 'unknown')}")
        self.logger.info(f"Open files: {fd_info.get('open_files', 'unknown')}")
        self.logger.info(f"Network connections: {fd_info.get('connections', 'unknown')}")
        self.logger.info(f"Memory RSS: {fd_info.get('memory_info', {}).get('rss', 'unknown')} bytes")
        self.logger.info(f"Child processes count: {len(children)}")

        if children:
            self.logger.warning(f"Active child processes:")
            for child in children:
                self.logger.warning(f"  PID {child['pid']}: {child['cmdline']} (status: {child['status']})")

        self.logger.info(f"=== End System State: {context} ===")

    def wait_for_children_cleanup(self, timeout: int = 3) -> bool:
        """Wait for child processes to be cleaned up"""
        self.logger.debug(f"Waiting for child cleanup (timeout: {timeout}s)")

        start_time = time.time()
        while time.time() - start_time < timeout:
            children = self.get_child_processes()
            if not children:
                self.logger.debug("All child processes cleaned up")
                return True

            self.logger.debug(f"Still waiting for {len(children)} children to cleanup")
            time.sleep(0.2)

        children = self.get_child_processes()
        if children:
            self.logger.error(f"Timeout waiting for child cleanup. Remaining: {len(children)}")
            return False

        return True

    def terminate(self):
        """Terminate minishell process"""
        if not self.process:
            self.logger.debug("No process to terminate")
            return

        self.logger.info(f"Terminating minishell PID: {self.process.pid}")

        try:
            # Try graceful exit first
            if self.process.poll() is None:  # Process is still running
                self.logger.debug("Attempting graceful exit")
                self.process.stdin.write("exit\n")
                self.process.stdin.flush()

                try:
                    self.process.wait(timeout=2)
                    self.logger.info("Minishell terminated gracefully")
                except subprocess.TimeoutExpired:
                    self.logger.warning("Graceful termination timed out")

        except (BrokenPipeError, OSError) as e:
            self.logger.debug(f"Could not send exit command: {e}")

        # Force termination if still running
        if self.process.poll() is None:
            self.logger.warning("Forcing termination with SIGTERM")
            try:
                os.killpg(os.getpgid(self.process.pid), signal.SIGTERM)
                time.sleep(0.5)

                if self.process.poll() is None:
                    self.logger.warning("SIGTERM failed, using SIGKILL")
                    os.killpg(os.getpgid(self.process.pid), signal.SIGKILL)
                    time.sleep(0.2)

            except (OSError, ProcessLookupError) as e:
                self.logger.debug(f"Process cleanup error (likely already dead): {e}")

        self.process = None
        self.logger.info("Minishell process cleanup completed")

class TestFDManagement:
    """Test file descriptor management in minishell"""

    @classmethod
    def setup_class(cls):
        """Setup for test class"""
        cls.log_file = setup_logging()
        cls.logger = logging.getLogger(cls.__name__)
        cls.logger.info("=== Starting FD Management Tests ===")
        cls.logger.info(f"Current working directory: {os.getcwd()}")
        cls.logger.info(f"Python version: {sys.version}")
        cls.logger.info(f"Available system memory: {psutil.virtual_memory().total / (1024**3):.1f} GB")

    def setup_method(self, method):
        """Setup for each test"""
        self.tester = MinishellTester()
        self.logger = logging.getLogger(self.__class__.__name__)
        self.logger.info(f"\n{'='*60}")
        self.logger.info(f"STARTING TEST: {method.__name__}")
        self.logger.info(f"{'='*60}")

    def teardown_method(self, method):
        """Cleanup after each test"""
        self.logger.info(f"\n{'='*60}")
        self.logger.info(f"CLEANING UP TEST: {method.__name__}")
        self.logger.info(f"{'='*60}")

        if self.tester.process:
            self.tester.log_system_state("Before test cleanup")

        self.tester.terminate()

        # Clean up temp files
        temp_files = [".heredoc.temp", "test_input.txt", "test_output.txt", "output.txt"]
        for temp_file in temp_files:
            if os.path.exists(temp_file):
                os.remove(temp_file)
                self.logger.debug(f"Cleaned up temp file: {temp_file}")

        self.logger.info(f"TEST CLEANUP COMPLETED: {method.__name__}")

    def test_pipe_fd_cleanup_detailed(self):
        """Test that pipe file descriptors are properly closed with detailed logging"""
        self.logger.info("Testing pipe FD cleanup functionality")

        # Start minishell
        self.tester.start_minishell()
        self.tester.log_system_state("After minishell startup")

        initial_fd_info = self.tester.get_detailed_fd_info()
        initial_fd_count = initial_fd_info.get('num_fds', 0)

        # Test pipe commands that exercise your ft_exec_pipe function
        pipe_commands = [
            "echo hello | cat",
            "echo test1 | echo test2",
            "ls | head -3",
            "echo line1 | cat | wc -l"
        ]

        for i, cmd in enumerate(pipe_commands, 1):
            self.logger.info(f"\n--- Pipe Test {i}/{len(pipe_commands)}: {cmd} ---")

            before_fd_info = self.tester.get_detailed_fd_info()
            before_fd_count = before_fd_info.get('num_fds', 0)

            self.logger.info(f"FD count before command: {before_fd_count}")

            # Execute command
            self.tester.send_command_no_wait(cmd)

            # Wait for command completion
            time.sleep(0.8)

            # Check FD state after command
            after_fd_info = self.tester.get_detailed_fd_info()
            after_fd_count = after_fd_info.get('num_fds', 0)

            self.logger.info(f"FD count after command: {after_fd_count}")

            # Wait for child process cleanup
            cleanup_success = self.tester.wait_for_children_cleanup(timeout=2)
            self.logger.info(f"Child cleanup successful: {cleanup_success}")

            if not cleanup_success:
                self.logger.error(f"Child processes not cleaned up for command: {cmd}")
                # Don't fail immediately, log and continue

            # Check final FD state
            final_fd_info = self.tester.get_detailed_fd_info()
            final_fd_count = final_fd_info.get('num_fds', 0)

            fd_change = final_fd_count - before_fd_count
            self.logger.info(f"Net FD change for '{cmd}': {fd_change}")

            # Allow small FD increase but flag large increases
            if fd_change > 2:
                self.logger.warning(f"Large FD increase detected: {fd_change}")

            assert fd_change <= 5, f"Excessive FD increase for '{cmd}': {fd_change}"

        # Final system check
        final_fd_info = self.tester.get_detailed_fd_info()
        total_fd_change = final_fd_info.get('num_fds', 0) - initial_fd_count

        self.logger.info(f"\n=== PIPE TEST SUMMARY ===")
        self.logger.info(f"Initial FD count: {initial_fd_count}")
        self.logger.info(f"Final FD count: {final_fd_info.get('num_fds', 0)}")
        self.logger.info(f"Total FD change: {total_fd_change}")

        assert total_fd_change <= 3, f"Total FD leak detected: {total_fd_change}"
        self.logger.info("✅ Pipe FD cleanup test PASSED")

    def test_ft_dup_functionality_detailed(self):
        """Test ft_dup function with detailed logging"""
        self.logger.info("Testing ft_dup functionality")

        # Create test input file
        test_content = "test line 1\ntest line 2\ntest line 3\n"
        with open("test_input.txt", "w") as f:
            f.write(test_content)
        self.logger.info("Created test input file")

        self.tester.start_minishell()
        self.tester.log_system_state("After minishell startup for dup test")

        # Commands that exercise ft_dup
        dup_commands = [
            "cat < test_input.txt",
            "echo 'dup test output' > output.txt",
            "cat < test_input.txt > output.txt",
            "echo hello | cat > output.txt"
        ]

        try:
            for i, cmd in enumerate(dup_commands, 1):
                self.logger.info(f"\n--- Dup Test {i}/{len(dup_commands)}: {cmd} ---")

                before_fd_info = self.tester.get_detailed_fd_info()
                before_fd_count = before_fd_info.get('num_fds', 0)

                self.logger.info(f"FD count before: {before_fd_count}")

                # Execute command
                self.tester.send_command_no_wait(cmd)
                time.sleep(0.6)

                # Check for process cleanup
                cleanup_success = self.tester.wait_for_children_cleanup(timeout=2)

                after_fd_info = self.tester.get_detailed_fd_info()
                after_fd_count = after_fd_info.get('num_fds', 0)

                fd_change = after_fd_count - before_fd_count
                self.logger.info(f"FD count after: {after_fd_count} (change: {fd_change})")
                self.logger.info(f"Child cleanup: {cleanup_success}")

                # Verify output file was created for redirection commands
                if ">" in cmd:
                    if os.path.exists("output.txt"):
                        with open("output.txt", "r") as f:
                            content = f.read()
                        self.logger.info(f"Output file content: '{content.strip()}'")
                    else:
                        self.logger.warning("Expected output file not created")

                assert fd_change <= 4, f"Excessive FD growth for '{cmd}': {fd_change}"
                assert cleanup_success, f"Child process cleanup failed for '{cmd}'"

        finally:
            # Cleanup test files
            for f in ["test_input.txt", "output.txt"]:
                if os.path.exists(f):
                    os.remove(f)
                    self.logger.debug(f"Cleaned up: {f}")

        self.logger.info("✅ ft_dup functionality test PASSED")

    @classmethod
    def teardown_class(cls):
        """Cleanup after all tests"""
        cls.logger.info("\n" + "="*60)
        cls.logger.info("ALL FD MANAGEMENT TESTS COMPLETED")
        cls.logger.info(f"Test log saved to: {cls.log_file}")
        cls.logger.info("="*60)

        # Ensure log is flushed
        for handler in logging.root.handlers:
            handler.flush()

# Pytest configuration
def pytest_configure(config):
    """Configure pytest"""
    config.addinivalue_line("markers", "slow: marks tests as slow")

# Pytest hooks
def pytest_runtest_setup(item):
    """Log test start"""
    logging.info(f"\n🚀 PYTEST: Starting {item.name}")

def pytest_runtest_teardown(item, nextitem):
    """Log test end"""
    logging.info(f"✅ PYTEST: Completed {item.name}")

if __name__ == "__main__":
    pytest.main([__file__, "-v", "-s"])
