"""End-to-end checks use temporary logs and do not modify project data."""
import csv
import io
import os
from pathlib import Path
import signal
import subprocess
import tempfile
import time
import unittest

BINARY = str(Path("build/smart_power_monitor").resolve())


class MonitorTests(unittest.TestCase):
    def run_monitor(self, *args, input_text=""):
        return subprocess.run([BINARY, *args], input=input_text,
                              capture_output=True, text=True, timeout=5)

    def test_faults_energy_statistics_and_append(self):
        with tempfile.TemporaryDirectory() as directory:
            path = str(Path(directory) / "readings.csv")
            started = time.monotonic()
            result = self.run_monitor("--samples", "4", "--interval", "0.02",
                                      "--fault", "--csv", path)
            self.assertEqual(result.returncode, 0, result.stderr)
            # Closed stdin must not turn the timed loop into a busy loop.
            self.assertGreaterEqual(time.monotonic() - started, 0.05)
            with open(path) as stream:
                rows = list(csv.DictReader(stream))
            self.assertEqual(len(rows), 4)
            self.assertEqual([r["alarms"] for r in rows], ["NONE",
                             "OVERVOLTAGE|OVERCURRENT|HIGH_POWER", "UNDERVOLTAGE", "NONE"])
            self.assertEqual(float(rows[0]["energy_wh"]), 0)
            for index in range(1, 4):
                self.assertGreater(float(rows[index]["energy_wh"]),
                                   float(rows[index - 1]["energy_wh"]))
            self.assertIn("Alarm state changed: CLEARED", result.stdout)
            self.assertIn("Power min/max/avg: 20.000 / 75.000 / 36.250 W", result.stdout)
            result = self.run_monitor("--samples", "1", "--csv", path)
            self.assertEqual(result.returncode, 0, result.stderr)
            with open(path) as stream:
                rows = list(csv.DictReader(stream))
            self.assertEqual(len(rows), 5)
            self.assertEqual(float(rows[-1]["energy_wh"]), 0)

    def test_keyboard_stop(self):
        with tempfile.TemporaryDirectory() as directory:
            result = self.run_monitor("--csv", str(Path(directory) / "q.csv"), input_text="q\n")
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertIn("Monitoring stopped. Samples: 1", result.stdout)

    def test_bad_arguments_and_file_errors(self):
        for args in [("--samples", "-1"), ("--samples", "1x"), ("--interval", "nan"),
                     ("--interval", "0"), ("--interval", "86401"), ("--csv", ""),
                     ("--samples",), ("--unknown", "value")]:
            with self.subTest(args=args):
                self.assertNotEqual(self.run_monitor(*args).returncode, 0)
        with tempfile.TemporaryDirectory() as directory:
            result = self.run_monitor("--samples", "1", "--csv", directory)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn("Open CSV", result.stderr)
        if Path("/dev/full").exists():
            self.assertNotEqual(self.run_monitor("--samples", "1", "--csv", "/dev/full").returncode, 0)

    def test_signal_stop(self):
        with tempfile.TemporaryDirectory() as directory:
            process = subprocess.Popen([BINARY, "--csv", str(Path(directory) / "signal.csv")],
                                       stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                                       stderr=subprocess.PIPE, text=True)
            try:
                # The loop flushes stdout after each sample: wait until handlers are installed.
                while True:
                    line = process.stdout.readline()
                    if not line:
                        self.fail("Monitor exited before its first sample")
                    if line.startswith("Power min/max/avg:"):
                        break
                process.send_signal(signal.SIGINT)
                stdout, stderr = process.communicate(timeout=3)
                self.assertEqual(process.returncode, 0, stderr)
                self.assertIn("Monitoring stopped.", stdout)
            finally:
                if process.poll() is None:
                    process.kill()
                    process.communicate()


if __name__ == "__main__":
    unittest.main()
