"""Smoke tests for graph generation, solver agreement and failure handling."""
import csv
from io import StringIO
from pathlib import Path
from types import SimpleNamespace
import subprocess
import tempfile
import unittest
from unittest.mock import patch

import bench_flow as bench


class BenchmarkTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cache = bench.ROOT / ".cache"
        cache.mkdir(exist_ok=True)
        cls.work = tempfile.TemporaryDirectory(dir=cache)
        cls.addClassCleanup(cls.work.cleanup)
        cls.binary = bench.build(Path(cls.work.name), None)

    def test_cases(self):
        args = SimpleNamespace(acl=None, repeat=1, timeout=30)
        for name in bench.CASES:
            with self.subTest(case=name):
                times = bench.compare(self.binary, (name, 1, 42, 0), args, None)
                self.assertTrue(bench.update_worst({}, name, times))

    def test_dump(self):
        def dump(shuffle):
            cmd = [self.binary, "anti_fifo", "1", "42", str(shuffle), "dump"]
            header, *edges = subprocess.check_output(cmd, text=True).splitlines()
            n, m = map(int, header.split())
            self.assertEqual((n, m), (800, 1037))
            self.assertEqual(len(edges), m)
            return edges

        ordered = dump(0)
        shuffled = dump(1)
        self.assertEqual(shuffled, dump(1))
        self.assertNotEqual(ordered, shuffled)
        self.assertCountEqual(ordered, shuffled)

    def test_timeout(self):
        with patch.object(subprocess, "run", side_effect=subprocess.TimeoutExpired([], 1)):
            self.assertEqual(bench.measure([], "dinic", 1), ("timeout", ()))

    def test_continue_after_failure(self):
        output = StringIO()
        good = ("ok", (2, 1, 5, 1000000, 2000000, 3000000))
        args = SimpleNamespace(acl=None, repeat=2, timeout=1)
        with patch.object(bench, "measure", side_effect=[("timeout", ()), *([good] * 6)]):
            row = bench.compare(self.binary, ("ak", 1, 42, 0), args, csv.writer(output))
        self.assertFalse(bench.update_worst({}, "ak", row))
        self.assertEqual(row, {"dinic": "timeout", "fifo": 3000000, "hybrid": 3000000, "hpf": 3000000})
        output.seek(0)
        rows = list(csv.DictReader(output, fieldnames=bench.FIELDS))
        self.assertEqual([r["solver"] for r in rows], ["dinic", "fifo", "hybrid", "hpf", "fifo", "hybrid", "hpf"])
        self.assertEqual(rows[0]["value"], "")
        self.assertEqual(rows[-1]["total_ns"], "3000000")

    def test_worst_ratio(self):
        worst = {}
        bench.update_worst(worst, "a", {"dinic": 100, "fifo": 10})
        bench.update_worst(worst, "b", {"dinic": 200, "fifo": 400})
        self.assertEqual(worst, {"dinic": (10, "a"), "fifo": (2, "b")})


if __name__ == "__main__":
    unittest.main()
