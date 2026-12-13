# Which number should I cross out?

For Tall at the table, download [You roll](tall-you-roll.html) or [Someone else rolls](tall-they-roll.html). Open either HTML file in a browser to follow the diagram or print it.

Start with `tall` if you want to decide one mark at a time. For ordinary marks, skip as few numbers from 4 through 10 as possible, at most one. On a tie add to the row with more crosses. If you're willing to plan ahead on your own roll, try `pairs`. Ask **what color move will I have left?** for each white choice. Against a mix of simulated playing styles at four players, switching from `tall` to `pairs` raised win share from 44.18% to 46.95%.

[The rules](#one-roll) · [Choosing a tactic](#how-much-do-you-want-to-check) · [Worked decisions](#what-counts-as-a-skip) · [How sure are we?](#what-the-tournament-can-tell-you)

## One roll

In classic Qwixx, two to five people each keep their own score. The first to roll a six starts. The roller throws two white dice and one die of each open color, then announces the white sum. Everyone sees all the dice. Each roll has two phases, white first and color second.

```text
White dice   2 and 3        Red die   4

1. Everyone, including the roller
   2 + 3 = 5      Mark one 5 in any open row, or pass.
                         |
2. Roller only           v
   2 + 4 = 6      Mark red 6, OR
   3 + 4 = 7      mark red 7, OR
                  use either white with a different color
                  in that color's row, OR pass.
```

You can use a white die again. You can even use the same row twice. Each mark must go **to the right** of your last mark in that row. You can start partway along. Anything you skip is gone for good.

```text
Red and yellow count up.       2   3   4   5   6   7   ... 12
Example in red                     |   |   |   |
                                 old  lost |   color
                                         white

Green and blue count down.    12  11  10   9   8   7   ...  2
Example in blue                        |   |   |   |
                                     old  lost lost next mark
```

Only the roller pays for taking neither mark. That's one penalty worth minus five points, even if a legal move existed. Pass the dice to the left.

### Why a lock is worth two crosses

To mark the last number, 12 in red or yellow and 2 in green or blue, you need at least five earlier numbers in that row. Mark the number **and** the lock. The fifth number can come on white in the same roll:

```text
Red              Mark           Skip          Crosses    Points
Before           2, 3, 4, 5     none             4         10
White 6 + 1      7              6                5         15
White 6 + red 6  12 and lock    8, 9, 10, 11     7         28
```

Remove that die immediately. Nobody can use the row again. On white, everyone chooses at the same time, so several eligible players can earn the same lock. Count all those choices before moving on.

### When to stop and score

```text
White choices    Two or more rows closed?    yes: stop now
      | no
Color choice     Second row closed?          yes: stop now
      | no
No mark by the roller? Give one penalty. Fourth for that player? Stop.

Crosses in a row     0   1   2   3   4   5   6   7   8   9  10  11  12
Points               0   1   3   6  10  15  21  28  36  45  55  66  78
```

Stop as soon as two or more rows close or anyone takes a fourth penalty. If white ends the game, there is no color move or penalty. Add the row scores and subtract five per penalty. For example, rows with 7, 4, 3 and 1 crosses and one penalty give **28 + 10 + 6 + 1 − 5 = 40**. Highest total wins.

These are the [Gamewright rules](https://gamewright.com/pdfs/Rules/QwixxTM-RULES.pdf). The study picks a random first roller and splits a tied win equally. The tactics below are choices, not rules of the game.

## How much do you want to check?

The percentages are [win shares](results/README.md#win-shares-by-opponent) against the same mix of simulated opponents, with no added mistakes. Read down the column for your player count. Nobody in this list needs a history of past rolls or an opponent's score.

A **rescue** is a mark over your usual skip limit to avoid a penalty. The third column shows which phases you check for a rescue and how you break a tie between equally costly rescues.

| Tactic | Ordinary choices | Rescue options and ties | 2 | 3 | 4 | 5 |
|---|---|---|---:|---:|---:|---:|
| [flat](#what-counts-as-a-skip) | Skip at most one. | Color only, sheet order | 64.38 | 40.92 | 28.99 | 21.97 |
| [open](#what-counts-as-a-skip) | As `flat`, but allow three skips to start a row. | Color only, sheet order | 69.09 | 51.85 | 41.71 | 34.96 |
| [top](#what-counts-as-a-skip) | Count only skipped 4 through 10. Allow one. | Color only, sheet order | 70.49 | 53.31 | 43.15 | 36.47 |
| [tall](#where-should-the-white-6-go) | As `top`, but favor more crosses on ties. | Color only, fewer crosses | 70.97 | 54.20 | 44.18 | 37.44 |
| [rescue](#when-would-you-take-a-penalty) | As `tall`. | Both, more crosses | 71.76 | 55.15 | 45.10 | 38.22 |
| [double](#can-you-mark-the-same-row-twice) | Add a same-row check to `rescue`. | Both, more crosses | 72.39 | 56.07 | 46.00 | 39.09 |
| [chain](#can-you-save-the-best-color) | If `double` finds no such pair, protect the best color. | Both, more crosses | 73.16 | 56.76 | 46.57 | 39.58 |
| [pairTop](#which-plan-would-you-keep) | Compare plans. Use `top` for ties. | Both, sheet order | 73.07 | 56.32 | 46.02 | 38.98 |
| [pairs](#which-plan-would-you-keep) | Compare plans. Use `tall` for ties. | Both, fewer crosses | 73.45 | 57.17 | 46.95 | 39.87 |
| [cap](#when-would-you-take-a-penalty) | As `pairs`. | Both, fewer crosses. Check cost and penalties. | 74.09 | 57.09 | 46.72 | 39.63 |

### What every tactic does

See the [exact decisions tested](README.md#what-the-entries-do) for a compact reference.

1. Consider only legal marks. Take a lock first in each phase, even over the skip limit. Among locks choose the row with more crosses, then the first in sheet order, red, yellow, green, blue. Even `flat` counts crosses here. A lock can also end the game while you're behind. None of these tactics checks for that.
2. For an ordinary choice, take the mark with the lowest cost within your limit. Break ties as your tactic says, then by sheet order, then by the nearer number in that row. If nothing fits, pass unless you need a rescue. When someone else rolls, that's the whole decision.
3. On your roll, `flat`, `open`, `top` and `tall` choose white this way without looking ahead. The other six can change the white choice as shown below. A white lock still comes first.
4. After everyone marks white, check both whites with every remaining color on your updated sheet. Take the best acceptable color, even if it differs from the one you planned. If you have marked nothing and no color fits, try a [rescue](#when-would-you-take-a-penalty). You can't go back to white.

## What counts as a skip?

On someone else's roll, all your rows are empty. Here are three **alternative** white sums. Red wins any tie by sheet order.

```text
White sum     Numbers lost in red    flat     open     top
    4         2  3                   pass     red 4    red 4
    5         2  3  4                pass     red 5    red 5
    6         2  3  4  5             pass     pass     pass
```

`flat` counts every skipped number, even before your first mark. It saves space for a 2 or 3, but you might wait several turns for either. `open` accepts up to three skips on an empty row, then only one. Taking 5 now earns a point and makes 6 the next easy mark. If the next sum is 3, you've lost that chance in red.

`top` counts only skipped numbers from 4 through 10. Call each one a **hole**. Skipping 2 and 3 costs nothing by this measure, but you still lose those numbers. Starting green at 9 skips 12, 11 and 10, so it costs one hole. All tactics below use the same one-hole limit.

Why does the opening limit matter so much? On the first roll, if someone else rolls, `flat` accepts only white 2, 3, 11 or 12. Two fair dice have 36 equally likely ordered outcomes. Only six give those sums. `open` also takes 4, 5, 9 or 10, so it can start on **20 out of 36** rolls. At four players you get three white-only turns between your own rolls. Passing them all can leave you waiting while others build their rows.

The same count helps explain why `top` ignores the edges. Only one outcome makes 2 and two make 3, while six make 7. That proves how often the white sum appears, not that any skip is safe. You may also have a colored way to reach a rare number.

The cost changes ties too. If yellow already has 3 and red is empty, white 4 costs zero skips in yellow and two in red. `open` builds on yellow. `top` sees zero holes in both and starts red, earning one point instead of two.

## Where should the white 6 go?

Start with these earlier crosses. In each example, rows not shown are empty and all colors are open.

```text
White dice   3 + 3 = 6

Row       Earlier crosses    Skipped     Points for 6
Red                4 5       none        3    top picks this
Yellow         2 3 4 5       none        5    tall picks this
```

`top` breaks ordinary ties by sheet order. `tall` first favors more crosses. The scoring table gives a reason. A row with `k` crosses scores `1 + 2 + ... + k`, so the next cross adds exactly `k + 1`. Here yellow also reaches five, enough to lock later. That's a fact about this mark. It says nothing about your second mark.

## When would you take a penalty?

A rescue is an over-limit mark to avoid finishing your own roll blank. Suppose red has only 2, yellow is empty and green and blue have each reached 3 with four crosses. You roll two fours, red and yellow show 5, and green and blue show 1. Before white, no mark fits the ordinary limit.

```text
                  Red                 Yellow
White 8           skip 3 to 7         skip 2 to 7      4 holes either way
Color 9           skip 3 to 8         skip 2 to 8      5 holes either way

 tall             pass white, take yellow 9           +1 point
 rescue           take red 8, then red 9              +2 + 3 points
 pairs            take yellow 8, then yellow 9        +1 + 2 points
 cap              pass twice with 0 to 2 penalties   −5 points
```

Why take two marks on a rescue? Once you take 8, the 9 in that row costs **zero** holes. Check color again as usual.

* `flat`, `open`, `top` and `tall` can rescue **only on color**. Take the cheapest legal color. On a cost tie `tall` now favors fewer crosses, to spare the fuller row. The others use sheet order. Waiting for color can mean a bigger jump or no move at all.
* `rescue`, `double` and `chain` look across **both phases** if neither offers an acceptable mark before white. Take the cheapest legal mark, then prefer more crosses. Here red scores more, but the jump costs the chance to build that row one step at a time.
* `pairTop`, `pairs` and `cap` also compare both phases when no plan works. On a rescue tie `pairTop` uses sheet order. `pairs` and `cap` favor fewer crosses. That saves red here but gives up two points.

Finish rescue ties in sheet order, then nearer number, then white over an identical color move. If you planned on color but someone locks it on white, check the remaining colors again. Use the same rescue preferences if you're still blank and nothing fits. If nothing qualifies, take the penalty.

`cap` refuses a rescue costing **more than three holes** until you have three penalties. It keeps both rows available for smaller steps. If the game ends before those steps pay off, taking the penalty instead of both yellow marks cost eight points. With three penalties `cap` takes yellow 8 and 9 just like `pairs`, rather than end the game with a fourth.

## Can you mark the same row twice?

`double` and `chain` try a shorter search than listing whole plans. Start with `rescue`. Before choosing an ordinary white, look for acceptable whites that leave an acceptable color in **that same row**. Choose the best such white by `tall` rules. Recheck all colors afterward. If there is no such white, `double` uses `rescue` unchanged and `chain` tries to save a color.

```text
White dice   2 + 3 = 5      Red die   4      Other colors   1

Before            White             Red options afterward
Yellow 2 3 4      Yellow 5          Even 6 is too far. It skips 4 and 5.
Red    2 3        Red 5             6 follows at once. 7 skips just 6.
```

`rescue` takes the cheaper yellow 5 for four points. `double` spends one hole on red 5 to make red 6 affordable. It gets 3 + 4 points. But suppose green already has 12, 11 and 10 and its die shows 5. Green 8 now costs one hole. `double` still takes red twice, missing yellow 5 then green 8 for 4 + 4.

## Can you save the best color?

Return to the [white 6 example](#where-should-the-white-6-go), with red 4 and 5 and yellow 2 through 5. Now **you** rolled the two threes. The red, green and blue dice each show 1. Yellow shows 3. The only acceptable color is yellow 6. Neither white choice lets you mark its own row twice.

```text
                  White choice      Color left       Points gained
 tall or double   yellow 6          none                  5
 chain            red 6             yellow 6              3 + 5
```

`chain` first checks for [two marks in one row](#can-you-mark-the-same-row-twice). If that fails, find the best acceptable color before white. Pick the best acceptable white that doesn't land on or go past that square in its row. If every acceptable white spoils it, pass for the color only if it costs **strictly fewer holes** than the best white. Otherwise take that white. If no white fits, follow `rescue`.

Protecting one color can be a mistake when there's a good substitute. Give green three crosses at 12, 11 and 10, and change its die to 6. Now green 9 is free too. `chain` still protects yellow 6, the taller choice. It misses the chance to earn 5 + 4 instead of 3 + 5.

## Which plan would you keep?

Use that last roll with green 9 available. `pairTop`, `pairs` and `cap` compare **each acceptable white and passing**, up to five possibilities. For each, imagine the sheet after white. Find its best acceptable color or pass if none fits. Do not include rescues yet.

```text
White          Best color     Marks    Total holes    Points gained
Red 6          Yellow 6         2           0             3 + 5
Yellow 6       Green 9          2           0             5 + 4
Pass           Yellow 6         1           0                 5
```

Keep a plan with a color lock over one without. Next prefer more marks, then fewer total holes. Count holes on the second move **after** the first, including any holes on a lock. Break remaining ties by ranking the white choices as usual, then the color choices. A pass comes last in a tie. If no plan marks anything, compare rescues.

`pairTop` uses sheet order on ordinary cost ties. It takes red first and misses a point. `pairs` and `cap` favor more crosses, so yellow wins the white tie. They don't actually add up the points. If green had only one cross at 10, they'd still choose yellow then green for 5 + 2, losing to red then yellow for 3 + 5.

## What the tournament can tell you

Each opponent independently drew one of three habits with equal probability. Cautious players avoid skips, closers push fuller rows and eager players take almost any mark. These are assumptions, not observations of people. The main comparison used 400,000 tables per setting. Each tactic got the same seat, opponents and dice.

At **four players** against that mix without added mistakes, the changes below are in percentage points of win share. One point means one extra win per hundred tables on average, counting partial wins for ties.

| Change | Gain and margin |
|---|---:|
| `flat` to `open`, relax the opening limit | +12.71 ± 0.39 |
| `open` to `top`, count holes instead | +1.45 ± 0.26 |
| `top` to `tall`, count crosses on ties | +1.03 ± 0.26 |
| `tall` to `rescue`, compare rescues and change their ties | +0.92 ± 0.13 |
| `rescue` to `double`, check for two in a row | +0.90 ± 0.20 |
| `double` to `chain`, protect a color | +0.58 ± 0.14 |
| `chain` to `pairs`, compare plans instead | +0.37 ± 0.21 |
| `top` to `pairTop`, compare plans without height ties | +2.87 ± 0.20 |
| `tall` to `pairs`, compare plans with height ties | +2.77 ± 0.20 |

The last three gains include changes to rescues as well as planning. `pairs` breaks rescue ties in favor of fewer crosses, unlike `chain`. And `pairTop` and `pairs` can rescue on white, unlike `top` and `tall`. We can't tell how much planning alone contributed.

The [paired comparisons for every size](results/README.md#what-did-the-extra-decisions-buy) measure changes on matching tables before rounding. The [95% margins](README.md#uncertainty) cover all 2,109 estimates together, even after picking a leader. Using the unrounded figures, the last gain spans 2.57 to 2.96 points. The margins cover random tables under these assumptions, not mistakes in our picture of human play.

**Should you remember the penalty exception?** Switching from `pairs` to `cap` gained 0.64 ± 0.12 points at two, changed the result by −0.08 ± 0.12 at three, and lost 0.22 ± 0.10 at four and 0.24 ± 0.10 at five. At three, keep both in mind. The interval includes zero, which doesn't prove a tie. The same pattern held when opponents made random choices on 10% of decisions. But at three against closers alone, `cap` led clearly, while against eager players `pairs` led. See [leaders by style and mistake rate](results/README.md#which-leads-survived-the-comparisons).

Why might the exception help at two but hurt at four? One guess is that you get more turns as roller at a smaller table before someone locks the second row. More color choices could help you recover the five points you paid to keep a row open. The tournament tested the effect of the rule, not this explanation.

**What if the others know these tactics?** At four, `pairs` earned 27.77% against [opponents drawn from the ten tactics](results/README.md#field-with-0-mistakes), compared with 46.95% against the style mix. In a separate [two-player duel](results/README.md#direct-two-player-matches), `cap` earned 50.76% against `pairs`. Neither number predicts your chances against friends.

**What if you forget?** In a [smaller check](results/README.md#occasional-slips), opponents made random choices on 5% of decisions. Using `tall` instead of `pairs` on 5% of rolls at four players changed win share by −0.12 ± 0.27 points. All the slip intervals included zero. We couldn't measure a clear cost for those occasional slips. Playing the simpler rule every time is a different choice, measured above.
