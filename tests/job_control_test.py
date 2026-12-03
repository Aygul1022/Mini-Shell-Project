"""Linux PTY integration tests. Run with the compiled shell path."""
import os
import pathlib
import pty
import re
import select
import signal
import sys
import tempfile
import time
import unittest

EXE = str(pathlib.Path(sys.argv.pop()).resolve())

class JobTests(unittest.TestCase):
    def setUp(self):
        self.pid, self.fd = pty.fork()
        if self.pid == 0:
            os.execv(EXE, [EXE])
        self.read_until(b"mini-shell> ")

    def tearDown(self):
        try: os.kill(self.pid, signal.SIGTERM)
        except ProcessLookupError: pass
        deadline = time.monotonic() + 3
        while time.monotonic() < deadline:
            try:
                if os.waitpid(self.pid, os.WNOHANG)[0]: break
            except ChildProcessError: break
            time.sleep(.02)
        else:
            os.kill(self.pid, signal.SIGKILL)
            os.waitpid(self.pid, 0)
        os.close(self.fd)

    def read_until(self, needle, timeout=4):
        data = b""
        deadline = time.monotonic() + timeout
        while needle not in data and time.monotonic() < deadline:
            if select.select([self.fd], [], [], .1)[0]:
                try: chunk = os.read(self.fd, 65536)
                except OSError: break
                if not chunk: break
                data += chunk
        self.assertIn(needle, data, data.decode(errors="replace"))
        return data

    def command(self, command):
        os.write(self.fd, command.encode() + b"\n")
        return self.read_until(b"mini-shell> ")

    def test_background_reaped_while_idle(self):
        data = self.command("sleep 0.3 &")
        pid = int(re.search(rb"\[\d+\] (\d+)", data)[1])
        self.read_until(b"Done - sleep")
        self.assertFalse(pathlib.Path(f"/proc/{pid}").exists())

    def test_stop_resume_interrupt(self):
        os.write(self.fd, b"sleep 30\n")
        time.sleep(.2)
        os.write(self.fd, b"\x1a")
        data = self.read_until(b"mini-shell> ")
        job = re.search(rb"\[(\d+)\] Stopped", data)[1].decode()
        self.assertIn(b"Stopped", self.command("jobs"))
        self.command("bg %" + job)
        self.assertIn(b"Running", self.command("jobs"))
        os.write(self.fd, ("fg %" + job + "\n").encode())
        time.sleep(.2)
        os.write(self.fd, b"\x03")
        self.read_until(b"mini-shell> ")
        self.assertIn(b"alive", self.command("echo alive"))

    def test_shutdown_cleans_background(self):
        data = self.command("sleep 30 | cat &")
        pgid = int(re.search(rb"\[\d+\] (\d+)", data)[1])
        os.kill(self.pid, signal.SIGTERM)
        deadline = time.monotonic() + 3
        while time.monotonic() < deadline:
            try: os.killpg(pgid, 0)
            except ProcessLookupError: return
            time.sleep(.05)
        self.fail("process group survived shell shutdown")

    def test_pipeline_redirection(self):
        with tempfile.TemporaryDirectory() as root:
            source = pathlib.Path(root) / "input.txt"
            target = pathlib.Path(root) / "output.txt"
            source.write_text("error one\nok\nerror two\n")
            self.command(f'cat < "{source}" | grep error > "{target}"')
            self.assertEqual(target.read_text(), "error one\nerror two\n")
            self.command(f'echo third | cat >> "{target}"')
            self.assertTrue(target.read_text().endswith("third\n"))

    def test_invalid_job_recovers(self):
        self.assertIn(b"no such job", self.command("fg %99999"))
        self.assertIn(b"invalid job ID", self.command("bg nope"))
        self.assertIn(b"alive", self.command("echo alive"))

if __name__ == "__main__": unittest.main()
