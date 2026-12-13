# Qwixx strategy study

Tall cheat sheets: [You roll](tall-you-roll.html) or [Someone else rolls](tall-they-roll.html). On GitHub, use **Download raw file** and open the HTML in a browser. Each sheet works offline and prints on its own. Keep both files in one folder so the link at the top of each sheet can switch to the other.

[Start with the illustrated guide](GUIDE.md) to learn the rules, compare ten tactics on example rolls and see what the extra decisions bought in win share.

This is a batch comparison of decisions, not a playable game. The [tournament tables](results/README.md) show how often each rule finished first in simulations. No human games went into the model. In particular, changing the opponents can change the answer much more than changing a tie rule.

Against the equal mix with no simulated mistakes, `pairs` won 73.45%, 57.17%, 46.95% and 39.87% at two through five seats. Compared with `tall`, looking at both moves together added 2.49, 2.96, 2.77 and 2.43 percentage points. The extra penalty rule in `cap` added another 0.64 points at two, made no clear difference at three, and cost about a quarter point at four and five. The [paired margins](results/README.md#what-did-the-extra-decisions-buy) account for comparing all ten entries.

## What the entries do

Read [Gamewright's English rules](https://gamewright.com/pdfs/Rules/QwixxTM-RULES.pdf) for legal moves. These are the choices under test:

* A gap counts the numbers you would skip, including at the start. A **hole** counts only skipped numbers from 4 through 10. For instance, starting red at 5 skips three boxes but costs one hole. Count in the direction of the row, including in green and blue.
* Take a legal lock before anything else in that phase. Among locks choose more existing crosses, then sheet order: red, yellow, green, blue. This applies even to the simplest entries. A lock needs five earlier number crosses on that row.
* Otherwise choose the cheapest acceptable mark, then use the tie rule below, then sheet order, then the nearer number in that row. A pass ranks last. Never consider an illegal mark.
* Everyone independently picks at most one white mark. Only the roller considers a colored mark. Check both white dice with each available color. After the white choices, recompute the best color on the updated sheet, even if you expected a different follow-up.
* By default take the best acceptable white or pass, then do the same for color. If the roller is still blank with no acceptable color, rescue by taking the cheapest legal color even over the limit. A rescue tie goes to the shorter row if the usual tie rule uses height, otherwise to sheet order. If nothing works, take the penalty. Never go back for white.

| Entry | Acceptable cost and ties | What the roller adds |
|---|---|---|
| `flat` | Gap at most one. Sheet order. | Nothing. |
| `open` | As flat, but gap up to three to start a row. | Nothing. |
| `top` | At most one hole. Sheet order. | Nothing. |
| `tall` | At most one hole. More crosses first on ties. | Nothing. |
| `rescue` | As tall. | Compare both phases to avoid a miss. Use taller rows for rescue ties too. |
| `double` | As rescue. | First check which white moves allow a second mark in the same row. |
| `chain` | As double. | If there is no double, try to save the best color. |
| `pairTop` | As top. | Compare planned pairs, including passes. |
| `pairs` | As tall. | Compare planned pairs, including passes. |
| `cap` | As pairs. | Decline rescues over three holes until you have three penalties. |

No entry remembers past dice or tracks rivals' scores. Height means counting your crosses in a row. The additional work in the last six entries happens on your own turn:

1. For `rescue`, `double` and `chain`, if neither phase offers an acceptable mark before crossing white, compare all legal marks across both phases. Take the cheapest, then taller, then sheet order, then nearer, then white on an exact tie. If a planned color disappears and you are still blank, rescue on color.
2. For `double` and `chain`, after checking for a white lock, prefer an acceptable white that leaves an acceptable color in that row. Rank qualifying whites as usual. You need not use that color afterward. If there is no such white, `double` makes the usual white choice.
3. For `chain` with no double, find the best acceptable color before white. Exclude whites that use or pass that square in that row. Choose the best remaining acceptable white. If none remains, pass for the color only if it costs strictly less than the best acceptable white. With no acceptable white, the rescue rule still applies.
4. For `pairTop`, `pairs` and `cap`, take a white lock first. Otherwise try each acceptable white and passing white. For each, find its best acceptable color or pass. Prefer a plan containing a color lock, then more marks, then fewer total holes. Count the second cost after the first mark. Break ties by the usual ranking of the white choice, then the color. If no plan marks anything, compare rescues across phases as above, but use shorter rows on tied costs for `pairs` and `cap`, and sheet order for `pairTop`.

## Table assumptions

Each comparison uses two through five seats separately. The focal player sits at seat zero and the first roller is uniform over seats. Play passes to the next seat after each roll. This randomizes who goes first without using a starting roll as a scoring roll.

All white choices see the same rows. Apply them together, credit each eligible co-locker, remove each locked die once, and stop immediately at two or more closed rows. In that case there is no color action or penalty. Otherwise a fifth white cross can enable a lock on color that turn. Only a roller blank after both actions gets a penalty. A fourth penalty ends the sample. A row with `k` crosses including a lock scores `k(k+1)/2`. Subtract five per penalty. Tied leaders split one win equally.

The style opponents make sequential decisions with actual gaps, not holes, and prefer more crosses on tied costs. A tied color rescue favors fewer crosses. They always take available locks.

| Style | Assumption |
|---|---|
| Cautious | Allow one skip, two on an empty row. |
| Closer | Allow two skips, three to open or after a lock. Before comparing gaps, favor the row with more crosses, treating four or more as four. Ignore this priority on rescue. |
| Eager | Take any legal mark, preferring the smallest gap. |

Each style plays alone and in a mix where every opponent independently draws a style with equal probability. At 0% or 10% per opposing decision, replace that choice with a uniform draw among distinct legal marks and pass. That draw can agree with the original choice. The separate field draws opponents independently from all ten entries, including mirrors, without errors. Direct duels compare each pair of entries at two seats.

The smaller slip study gives opponents in the mix a 5% mistake rate. On 5% of rolls, independently, the focal player uses the fallback listed in the [slip table](results/README.md#occasional-slips) for the entire roll. This measures the cost of forgetting a specific part of the rule. Every slip interval included zero, so these checks could not resolve the cost. For the effect of using the simpler rule throughout a game, see the [paired differences](results/README.md#what-did-the-extra-decisions-buy) at the two main opponent mistake rates. Neither mistake rate estimates how people play.

## Uncertainty

One random table is one observation. For each entry on that table we reuse the same opponents, starting seat, six die draws per turn and mistake draws per seat and phase. A closed die's draw is unused. Separate random streams keep these draws aligned if choices change. The CSV records sums and sums of squares of win shares and of **paired differences**. No estimate treats seats within a table as independent.

For `n` independent tables, sample variance `v` and outcome range width `w`, the margin before conversion to percentage points is

```text
L = log(4 × 2109 / 0.05)
margin = sqrt(2 v L / n) + 7 w L / (3 (n - 1))
```

This applies [Maurer and Pontil, theorem 4](https://arxiv.org/abs/0907.3740) to both tails after rescaling. Use width one for shares and two for differences. A union bound covers 36 settings times 55 estimates, 45 duels and 84 slip estimates. It still applies when we pick the observed leader after looking at every result. The table compares each alternative directly with that leader using unrounded paired bounds. A difference that includes zero does not prove a tie. These margins describe random tables under the stated assumptions, not model error or human opponents.

## Reproduce the study

The four files in `results/` came from [GitHub Actions run 49116067290](https://github.com/djosh34/qwixx/actions/runs/49116067290) at `e1e2898`. The [short local screens](https://github.com/djosh34/qwixx/issues/8) used different seeds. We chose the ten entries before the tournament. Gates, ladder, watch and clockSimple ran close to the one-hole rule in the first screen but added decisions without a clear gain. We left them out of the fresh comparison, so the reported leaders are leaders only among the ten tested entries.

Use a C++20 compiler, Make and Python 3.9 or later. No extra libraries are needed.

```sh
make -j2 check
./study 3 1000 1234 > pilot.csv   # players, tables per setting, seed
python3 report.py                 # read results/2.csv through results/5.csv
python3 report.py --csv > intervals.csv
```

For ordinary cells `versus` identifies the rule subtracted from `policy`. In a duel it identifies the opponent and the estimate is the first rule's share. In a slip change it identifies the fallback, and the difference is slipped minus normal. The report checks that paired means agree with the corresponding shares.

The [tournament workflow](.github/workflows/tournament.yml) runs only on manual dispatch or pushes under `validation/`. It saves four CSV artifacts with fresh 64-bit seeds. Download them into one directory and run `python3 report.py DIRECTORY`. For exact inputs see the [replay commands](results/README.md#replay). Routine checks use short batches only.
