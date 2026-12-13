"""Read the four tournament CSVs. Print Markdown or every estimate as CSV."""

import argparse
import csv
import itertools
import math
import sys
from pathlib import Path
from typing import NamedTuple

FIELD = "flat open top tall rescue double chain pairTop pairs cap".split()
CELLS = [(pool, error) for pool in ("mix", "cautious", "closer", "eager")
         for error in (0, 10)] + [("field", 0)]
SLIPS = dict(tall="top", rescue="tall", double="rescue", chain="double",
             pairTop="top", pairs="tall", cap="pairs")
SIZES = range(2, 6)


def expected():
    for size in SIZES:
        for pool, error in CELLS:
            for i, policy in enumerate(FIELD):
                for other in FIELD[:i] + [""]:
                    yield size, pool, error, policy, other
        for policy, fallback in SLIPS.items():
            yield size, "normal", 5, policy, ""
            yield size, "slipped", 5, policy, ""
            yield size, "change", 5, policy, fallback
    for a, b in itertools.combinations(FIELD, 2):
        yield 2, "duel", 0, b, a


# Union over all reported means and paired differences, including both tails.
FAMILY = set(expected())
LOG = math.log(4 * len(FAMILY) / 0.05)


class Estimate(NamedTuple):
    mean: float
    radius: float

    def __str__(self):
        return f"{self.mean:.2f} ± {self.radius:.2f}"


def interval(n, total, squares, difference):
    """Empirical Bernstein bound for observations in [0,1] or [-1,1]."""
    mean = total / n
    variance = max(0, (squares - total * mean) / (n - 1))
    width = 2 if difference else 1
    radius = math.sqrt(2 * variance * LOG / n) + 7 * width * LOG / (3 * (n - 1))
    return Estimate(100 * mean, 100 * radius)


def read(directory):
    estimates = {}
    seeds = {}
    games = None
    for size in SIZES:
        with (directory / f"{size}.csv").open(newline="") as source:
            for row in csv.DictReader(source):
                pool, policy, other = row["pool"], row["policy"], row["versus"]
                key = size, pool, int(row["error"]), policy, other
                if key not in FAMILY or key in estimates or int(row["players"]) != size:
                    raise ValueError(f"Unexpected or duplicate cell: {key}")
                seed, n = int(row["seed"]), int(row["games"])
                if seeds.setdefault(size, seed) != seed:
                    raise ValueError(f"Mixed seeds for size {size}")
                if games is None:
                    games = n
                slips = pool in ("normal", "slipped", "change")
                if n < 2 or n != (games // 10 if slips else games):
                    raise ValueError(f"Inconsistent game count: {key}")
                difference = bool(other) and pool != "duel"
                total, squares = float(row["sum"]), float(row["squares"])
                if not (total * total / n - 1e-5 <= squares <= n and (difference or 0 <= total <= n)):
                    raise ValueError(f"Invalid sample moments: {key}")
                estimates[key] = interval(n, total, squares, difference)
    if estimates.keys() != FAMILY or len(set(seeds.values())) != len(SIZES):
        raise ValueError("Incomplete comparison or repeated seed")
    for (size, pool, error, policy, other), estimate in estimates.items():
        if not other or pool == "duel":
            continue
        if pool == "change":
            a = estimates[size, "slipped", error, policy, ""]
            b = estimates[size, "normal", error, policy, ""]
        else:
            a = estimates[size, pool, error, policy, ""]
            b = estimates[size, pool, error, other, ""]
        if abs(a.mean - b.mean - estimate.mean) > 1e-6:
            raise ValueError(f"Unmatched difference: {size}, {pool}, {policy}, {other}")
    return estimates, games, seeds


def delta(data, size, pool, error, a, b):
    if (size, pool, error, a, b) in data:
        return data[size, pool, error, a, b]
    mean, radius = data[size, pool, error, b, a]
    return Estimate(-mean, radius)


def table(header, rows):
    print("\n| " + " | ".join(header) + " |")
    print("|" + "---|" * len(header))
    for row in rows:
        print("| " + " | ".join(map(str, row)) + " |")


def markdown(data, games, seeds):
    print("# Tournament estimates\n")
    print(f"Each entry played {games:,} tables per setting. The slip check used {games // 10:,}.")
    print("Win shares are percentages. Differences and margins are percentage points.")
    print(f"The margins cover all {len(data):,} estimates together at 95% under the simulation model.")
    print("See [the methods and exact decisions](../README.md).")
    print("\n## Which leads survived the comparisons?\n")
    print("The last column lists every other rule whose paired difference from the observed leader")
    print("includes zero. That does not establish equal performance. Error is the opponent mistake rate.")
    rows = []
    for pool, error in CELLS:
        for size in SIZES:
            cell = size, pool, error
            leader = max(FIELD, key=lambda p: data[cell + (p, "")].mean)
            close = []
            for p in FIELD:
                if p != leader:
                    gap = delta(data, *cell, leader, p)
                    if gap.mean <= gap.radius:
                        close.append(p)
            rows.append([pool, f"{error}%", size, leader, data[cell + (leader, "")], ", ".join(close) or "none"])
    table(["Opponents", "Error", "Players", "Leader", "Win share", "Not separated"], rows)
    print("\n## What did the extra decisions buy?\n")
    print("Paired changes against the equal mix. A positive number favors the first rule.")
    for error in (0, 10):
        print(f"\n### Mix with {error}% mistakes")
        comparisons = [
            ("Allow three skips to open", "open", "flat"),
            ("Count only skipped 4 through 10", "top", "open"),
            ("Count crosses to break ties", "tall", "top"),
            ("Compare rescues and favor taller rows", "rescue", "tall"),
            ("Look for a same-row follow-up", "double", "rescue"),
            ("Protect the best color", "chain", "double"),
            ("Compare pairs, ties by row order", "pairTop", "top"),
            ("Compare pairs, ties by height", "pairs", "tall"),
            ("Limit costly rescues", "cap", "pairs"),
            ("Use height ties when comparing pairs", "pairs", "pairTop"),
            ("Compare pairs instead of protecting color", "pairs", "chain"),
            ("Add pair comparisons and height ties", "pairs", "top"),
        ]
        table(["Decision", "Difference", "2", "3", "4", "5"],
              ([label, f"{a} minus {b}"] + [delta(data, s, "mix", error, a, b) for s in SIZES]
               for label, a, b in comparisons))
    print("\n## Win shares by opponent")
    for pool, error in CELLS:
        print(f"\n### {pool.capitalize()} with {error}% mistakes")
        table(["Rule", "2", "3", "4", "5"],
              ([p] + [data[s, pool, error, p, ""] for s in SIZES] for p in FIELD))
    print("\n## Direct two-player matches\n")
    print("The first rule receives the reported share. The second gets the rest.")
    table(["First", "Second", "First's share"],
          ([b, a, data[2, "duel", 0, b, a]] for a, b in itertools.combinations(FIELD, 2)))
    print("\n## Occasional slips\n")
    print("Both sides face the mix at 5% opponent mistakes. On 5% of rolls the tested player")
    print("uses the fallback for that whole roll. Change is slipped minus normal.")
    print("For full-time use of the fallback, compare the [paired differences](#what-did-the-extra-decisions-buy) above.")
    table(["Players", "Rule", "Fallback", "Normal", "Slipped", "Change"],
          ([s, p, f, data[s, "normal", 5, p, ""], data[s, "slipped", 5, p, ""], data[s, "change", 5, p, f]]
           for s in SIZES for p, f in SLIPS.items()))
    print("\n## Replay\n\n```sh")
    for size, seed in seeds.items():
        print(f"./study {size} {games} {seed} > {size}.csv")
    print("```")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path, nargs="?", default=Path("results"))
    parser.add_argument("--csv", action="store_true", help="include every paired interval")
    args = parser.parse_args()
    try:
        data, games, seeds = read(args.directory)
    except (OSError, ValueError, KeyError, TypeError, csv.Error) as exc:
        parser.error(str(exc))
    if args.csv:
        out = csv.writer(sys.stdout)
        out.writerow(["players", "pool", "error", "policy", "versus", "mean_pct", "margin_pp"])
        for key in expected():
            out.writerow([*key, *data[key]])
    else:
        markdown(data, games, seeds)


if __name__ == "__main__":
    main()
