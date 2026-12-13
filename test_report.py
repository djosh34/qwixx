import math
import subprocess
import tempfile
import unittest
from pathlib import Path

import report


class ReportTests(unittest.TestCase):
    def test_intervals(self):
        # Four paired changes: +1, -1, 0, 0. Sample variance is 2/3.
        expected = 100 * (math.sqrt(report.LOG / 3) + 14 * report.LOG / 9)
        estimate = report.interval(4, 0, 2, True)
        self.assertEqual(estimate.mean, 0)
        self.assertAlmostEqual(estimate.radius, expected)
        self.assertGreater(report.interval(400000, 0, 0, True).radius, 0)

    def test_complete_replay(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp)
            for size in report.SIZES:
                args = ["./study", str(size), "100", str(100 + size)]
                output = subprocess.check_output(args)
                self.assertEqual(output, subprocess.check_output(args))
                (path / f"{size}.csv").write_bytes(output)
            data, games, seeds = report.read(path)
            self.assertEqual(games, 100)
            self.assertEqual(len(seeds), 4)
            self.assertEqual(len(data), 4 * (9 * 55 + 7 * 3) + 45)
            gap = report.delta(data, 4, "mix", 10, "top", "pairs")
            self.assertEqual(-gap.mean, data[4, "mix", 10, "pairs", "top"].mean)
            with (path / "5.csv").open("ab") as target:
                target.write(output.splitlines(keepends=True)[1])
            with self.assertRaisesRegex(ValueError, "duplicate"):
                report.read(path)

    def test_invalid_args(self):
        for args in [(1, 50, 0), (6, 50, 0), (4, 0, 0), (2, 20, "3x")]:
            result = subprocess.run(["./study", *map(str, args)], capture_output=True)
            self.assertNotEqual(result.returncode, 0)
            self.assertFalse(result.stdout)


if __name__ == "__main__":
    unittest.main()
