"""Summarize exploratory batches. These rankings are for tuning, not inference."""

import csv
import sys
from collections import defaultdict
from statistics import mean


totals = defaultdict(float)
counts = defaultdict(int)
for path in sys.argv[1:]:
    with open(path, newline="") as source:
        for row in csv.DictReader(source):
            if not row["versus"]:
                key = row["policy"], row["pool"], row["players"]
                totals[key] += float(row["sum"])
                counts[key] += int(row["games"])

columns = sorted({(pool, n) for _, pool, n in totals})
rates = {}
for policy in sorted({p for p, _, _ in totals}):
    rates[policy] = [100 * totals[policy, pool, n] / counts[policy, pool, n] for pool, n in columns]
print("policy      ", *(f"{pool[:4] + n:>6}" for pool, n in columns))
for policy in sorted(rates, key=lambda p: -mean(rates[p])):
    print(f"{policy:12}", *(f"{rate:6.2f}" for rate in rates[policy]))
