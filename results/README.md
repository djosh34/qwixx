# Tournament estimates

Each entry played 400,000 tables per setting. The slip check used 40,000.
Win shares are percentages. Differences and margins are percentage points.
The margins cover all 2,109 estimates together at 95% under the simulation model.
See [the methods and exact decisions](../README.md).

## Which leads survived the comparisons?

The last column lists every other rule whose paired difference from the observed leader
includes zero. That does not establish equal performance. Error is the opponent mistake rate.

| Opponents | Error | Players | Leader | Win share | Not separated |
|---|---|---|---|---|---|
| mix | 0% | 2 | cap | 74.09 ± 0.34 | none |
| mix | 0% | 3 | pairs | 57.17 ± 0.39 | cap |
| mix | 0% | 4 | pairs | 46.95 ± 0.39 | none |
| mix | 0% | 5 | pairs | 39.87 ± 0.38 | none |
| mix | 10% | 2 | cap | 83.65 ± 0.29 | none |
| mix | 10% | 3 | pairs | 70.34 ± 0.36 | cap |
| mix | 10% | 4 | pairs | 61.41 ± 0.38 | none |
| mix | 10% | 5 | pairs | 54.70 ± 0.39 | none |
| cautious | 0% | 2 | cap | 57.31 ± 0.39 | none |
| cautious | 0% | 3 | cap | 41.17 ± 0.38 | pairs |
| cautious | 0% | 4 | pairs | 33.33 ± 0.37 | none |
| cautious | 0% | 5 | pairs | 28.66 ± 0.35 | none |
| cautious | 10% | 2 | cap | 73.95 ± 0.34 | none |
| cautious | 10% | 3 | cap | 59.17 ± 0.38 | none |
| cautious | 10% | 4 | cap | 49.71 ± 0.39 | pairs |
| cautious | 10% | 5 | pairs | 43.43 ± 0.39 | none |
| closer | 0% | 2 | cap | 75.09 ± 0.34 | none |
| closer | 0% | 3 | cap | 58.93 ± 0.38 | none |
| closer | 0% | 4 | cap | 49.45 ± 0.39 | pairs |
| closer | 0% | 5 | cap | 43.54 ± 0.39 | pairs |
| closer | 10% | 2 | cap | 84.34 ± 0.29 | none |
| closer | 10% | 3 | cap | 71.50 ± 0.35 | none |
| closer | 10% | 4 | cap | 62.75 ± 0.38 | pairs |
| closer | 10% | 5 | pairs | 56.72 ± 0.39 | cap |
| eager | 0% | 2 | cap | 89.69 ± 0.24 | none |
| eager | 0% | 3 | pairs | 80.52 ± 0.31 | none |
| eager | 0% | 4 | pairs | 75.82 ± 0.34 | none |
| eager | 0% | 5 | pairs | 72.77 ± 0.35 | none |
| eager | 10% | 2 | cap | 92.51 ± 0.21 | none |
| eager | 10% | 3 | pairs | 84.74 ± 0.28 | none |
| eager | 10% | 4 | pairs | 79.93 ± 0.31 | none |
| eager | 10% | 5 | pairs | 76.84 ± 0.33 | none |
| field | 0% | 2 | cap | 54.09 ± 0.39 | none |
| field | 0% | 3 | cap | 36.63 ± 0.38 | pairs |
| field | 0% | 4 | pairs | 27.77 ± 0.35 | none |
| field | 0% | 5 | pairs | 22.42 ± 0.33 | none |

## What did the extra decisions buy?

Paired changes against the equal mix. A positive number favors the first rule.

### Mix with 0% mistakes

| Decision | Difference | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|
| Allow three skips to open | open minus flat | 4.70 ± 0.34 | 10.93 ± 0.38 | 12.71 ± 0.39 | 12.99 ± 0.38 |
| Count only skipped 4 through 10 | top minus open | 1.40 ± 0.24 | 1.46 ± 0.26 | 1.45 ± 0.26 | 1.51 ± 0.25 |
| Count crosses to break ties | tall minus top | 0.48 ± 0.23 | 0.89 ± 0.25 | 1.03 ± 0.26 | 0.97 ± 0.25 |
| Compare rescues and favor taller rows | rescue minus tall | 0.79 ± 0.14 | 0.95 ± 0.14 | 0.92 ± 0.13 | 0.78 ± 0.12 |
| Look for a same-row follow-up | double minus rescue | 0.63 ± 0.20 | 0.92 ± 0.21 | 0.90 ± 0.20 | 0.87 ± 0.18 |
| Protect the best color | chain minus double | 0.78 ± 0.15 | 0.69 ± 0.15 | 0.58 ± 0.14 | 0.48 ± 0.13 |
| Compare pairs, ties by row order | pairTop minus top | 2.58 ± 0.20 | 3.01 ± 0.21 | 2.87 ± 0.20 | 2.51 ± 0.18 |
| Compare pairs, ties by height | pairs minus tall | 2.49 ± 0.21 | 2.96 ± 0.21 | 2.77 ± 0.20 | 2.43 ± 0.18 |
| Limit costly rescues | cap minus pairs | 0.64 ± 0.12 | -0.08 ± 0.12 | -0.22 ± 0.10 | -0.24 ± 0.10 |
| Use height ties when comparing pairs | pairs minus pairTop | 0.39 ± 0.22 | 0.84 ± 0.25 | 0.92 ± 0.26 | 0.89 ± 0.25 |
| Compare pairs instead of protecting color | pairs minus chain | 0.29 ± 0.21 | 0.40 ± 0.22 | 0.37 ± 0.21 | 0.30 ± 0.20 |
| Add pair comparisons and height ties | pairs minus top | 2.96 ± 0.27 | 3.85 ± 0.29 | 3.79 ± 0.29 | 3.40 ± 0.28 |

### Mix with 10% mistakes

| Decision | Difference | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|
| Allow three skips to open | open minus flat | 3.78 ± 0.31 | 10.43 ± 0.38 | 13.49 ± 0.39 | 14.79 ± 0.40 |
| Count only skipped 4 through 10 | top minus open | 1.26 ± 0.21 | 1.43 ± 0.24 | 1.54 ± 0.25 | 1.67 ± 0.25 |
| Count crosses to break ties | tall minus top | 0.29 ± 0.20 | 0.77 ± 0.24 | 0.97 ± 0.25 | 1.01 ± 0.26 |
| Compare rescues and favor taller rows | rescue minus tall | 0.67 ± 0.13 | 0.88 ± 0.14 | 0.86 ± 0.14 | 0.80 ± 0.13 |
| Look for a same-row follow-up | double minus rescue | 0.51 ± 0.18 | 0.75 ± 0.19 | 0.77 ± 0.19 | 0.78 ± 0.18 |
| Protect the best color | chain minus double | 0.55 ± 0.13 | 0.58 ± 0.14 | 0.53 ± 0.13 | 0.46 ± 0.13 |
| Compare pairs, ties by row order | pairTop minus top | 1.98 ± 0.18 | 2.62 ± 0.20 | 2.62 ± 0.19 | 2.41 ± 0.18 |
| Compare pairs, ties by height | pairs minus tall | 1.97 ± 0.18 | 2.52 ± 0.20 | 2.51 ± 0.19 | 2.36 ± 0.18 |
| Limit costly rescues | cap minus pairs | 0.58 ± 0.11 | -0.01 ± 0.12 | -0.23 ± 0.11 | -0.26 ± 0.10 |
| Use height ties when comparing pairs | pairs minus pairTop | 0.29 ± 0.20 | 0.67 ± 0.23 | 0.86 ± 0.25 | 0.96 ± 0.25 |
| Compare pairs instead of protecting color | pairs minus chain | 0.24 ± 0.19 | 0.31 ± 0.21 | 0.35 ± 0.20 | 0.32 ± 0.20 |
| Add pair comparisons and height ties | pairs minus top | 2.27 ± 0.24 | 3.30 ± 0.27 | 3.47 ± 0.28 | 3.36 ± 0.28 |

## Win shares by opponent

### Mix with 0% mistakes

| Rule | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| flat | 64.38 ± 0.38 | 40.92 ± 0.39 | 28.99 ± 0.36 | 21.97 ± 0.32 |
| open | 69.09 ± 0.36 | 51.85 ± 0.39 | 41.71 ± 0.39 | 34.96 ± 0.37 |
| top | 70.49 ± 0.36 | 53.31 ± 0.39 | 43.15 ± 0.39 | 36.47 ± 0.38 |
| tall | 70.97 ± 0.36 | 54.20 ± 0.39 | 44.18 ± 0.39 | 37.44 ± 0.38 |
| rescue | 71.76 ± 0.35 | 55.15 ± 0.39 | 45.10 ± 0.39 | 38.22 ± 0.38 |
| double | 72.39 ± 0.35 | 56.07 ± 0.39 | 46.00 ± 0.39 | 39.09 ± 0.38 |
| chain | 73.16 ± 0.35 | 56.76 ± 0.39 | 46.57 ± 0.39 | 39.58 ± 0.38 |
| pairTop | 73.07 ± 0.35 | 56.32 ± 0.39 | 46.02 ± 0.39 | 38.98 ± 0.38 |
| pairs | 73.45 ± 0.35 | 57.17 ± 0.39 | 46.95 ± 0.39 | 39.87 ± 0.38 |
| cap | 74.09 ± 0.34 | 57.09 ± 0.39 | 46.72 ± 0.39 | 39.63 ± 0.38 |

### Mix with 10% mistakes

| Rule | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| flat | 75.77 ± 0.34 | 55.19 ± 0.39 | 42.91 ± 0.39 | 34.88 ± 0.37 |
| open | 79.55 ± 0.32 | 65.62 ± 0.37 | 56.40 ± 0.39 | 49.66 ± 0.39 |
| top | 80.81 ± 0.31 | 67.04 ± 0.37 | 57.94 ± 0.39 | 51.33 ± 0.39 |
| tall | 81.10 ± 0.31 | 67.81 ± 0.37 | 58.90 ± 0.38 | 52.34 ± 0.39 |
| rescue | 81.77 ± 0.30 | 68.70 ± 0.36 | 59.76 ± 0.38 | 53.14 ± 0.39 |
| double | 82.28 ± 0.30 | 69.45 ± 0.36 | 60.53 ± 0.38 | 53.92 ± 0.39 |
| chain | 82.83 ± 0.30 | 70.03 ± 0.36 | 61.07 ± 0.38 | 54.38 ± 0.39 |
| pairTop | 82.79 ± 0.30 | 69.67 ± 0.36 | 60.55 ± 0.38 | 53.74 ± 0.39 |
| pairs | 83.07 ± 0.30 | 70.34 ± 0.36 | 61.41 ± 0.38 | 54.70 ± 0.39 |
| cap | 83.65 ± 0.29 | 70.32 ± 0.36 | 61.19 ± 0.38 | 54.43 ± 0.39 |

### Cautious with 0% mistakes

| Rule | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| flat | 43.71 ± 0.39 | 25.59 ± 0.34 | 17.35 ± 0.30 | 12.97 ± 0.26 |
| open | 49.88 ± 0.39 | 35.11 ± 0.37 | 28.16 ± 0.35 | 24.06 ± 0.33 |
| top | 51.59 ± 0.39 | 36.44 ± 0.38 | 29.35 ± 0.36 | 25.18 ± 0.34 |
| tall | 52.48 ± 0.39 | 37.55 ± 0.38 | 30.48 ± 0.36 | 26.33 ± 0.34 |
| rescue | 53.66 ± 0.39 | 38.66 ± 0.38 | 31.36 ± 0.36 | 27.04 ± 0.35 |
| double | 54.76 ± 0.39 | 39.84 ± 0.38 | 32.46 ± 0.37 | 27.95 ± 0.35 |
| chain | 55.92 ± 0.39 | 40.64 ± 0.38 | 33.02 ± 0.37 | 28.39 ± 0.35 |
| pairTop | 55.69 ± 0.39 | 40.08 ± 0.38 | 32.24 ± 0.37 | 27.56 ± 0.35 |
| pairs | 56.44 ± 0.39 | 41.09 ± 0.38 | 33.33 ± 0.37 | 28.66 ± 0.35 |
| cap | 57.31 ± 0.39 | 41.17 ± 0.38 | 33.14 ± 0.37 | 28.42 ± 0.35 |

### Cautious with 10% mistakes

| Rule | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| flat | 62.98 ± 0.38 | 43.33 ± 0.39 | 31.82 ± 0.36 | 24.93 ± 0.34 |
| open | 67.80 ± 0.37 | 52.99 ± 0.39 | 44.04 ± 0.39 | 38.21 ± 0.38 |
| top | 69.47 ± 0.36 | 54.65 ± 0.39 | 45.51 ± 0.39 | 39.74 ± 0.38 |
| tall | 69.97 ± 0.36 | 55.53 ± 0.39 | 46.59 ± 0.39 | 40.78 ± 0.38 |
| rescue | 70.92 ± 0.36 | 56.61 ± 0.39 | 47.55 ± 0.39 | 41.63 ± 0.38 |
| double | 71.74 ± 0.35 | 57.68 ± 0.39 | 48.56 ± 0.39 | 42.53 ± 0.39 |
| chain | 72.64 ± 0.35 | 58.56 ± 0.39 | 49.23 ± 0.39 | 43.08 ± 0.39 |
| pairTop | 72.62 ± 0.35 | 58.09 ± 0.39 | 48.63 ± 0.39 | 42.44 ± 0.39 |
| pairs | 73.01 ± 0.35 | 58.84 ± 0.39 | 49.65 ± 0.39 | 43.43 ± 0.39 |
| cap | 73.95 ± 0.34 | 59.17 ± 0.38 | 49.71 ± 0.39 | 43.31 ± 0.39 |

### Closer with 0% mistakes

| Rule | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| flat | 64.84 ± 0.37 | 43.90 ± 0.39 | 33.22 ± 0.37 | 27.20 ± 0.35 |
| open | 69.68 ± 0.36 | 53.23 ± 0.39 | 44.20 ± 0.39 | 38.66 ± 0.38 |
| top | 71.24 ± 0.36 | 54.99 ± 0.39 | 45.95 ± 0.39 | 40.33 ± 0.38 |
| tall | 71.70 ± 0.35 | 55.75 ± 0.39 | 46.77 ± 0.39 | 41.13 ± 0.38 |
| rescue | 72.53 ± 0.35 | 56.66 ± 0.39 | 47.63 ± 0.39 | 41.90 ± 0.39 |
| double | 73.17 ± 0.35 | 57.45 ± 0.39 | 48.34 ± 0.39 | 42.59 ± 0.39 |
| chain | 73.96 ± 0.34 | 58.17 ± 0.39 | 49.00 ± 0.39 | 43.11 ± 0.39 |
| pairTop | 73.81 ± 0.35 | 57.88 ± 0.39 | 48.58 ± 0.39 | 42.64 ± 0.39 |
| pairs | 74.28 ± 0.34 | 58.61 ± 0.39 | 49.35 ± 0.39 | 43.47 ± 0.39 |
| cap | 75.09 ± 0.34 | 58.93 ± 0.38 | 49.45 ± 0.39 | 43.54 ± 0.39 |

### Closer with 10% mistakes

| Rule | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| flat | 76.37 ± 0.33 | 57.01 ± 0.39 | 45.47 ± 0.39 | 38.40 ± 0.38 |
| open | 80.27 ± 0.31 | 66.63 ± 0.37 | 57.93 ± 0.39 | 51.95 ± 0.39 |
| top | 81.59 ± 0.31 | 68.19 ± 0.36 | 59.49 ± 0.38 | 53.56 ± 0.39 |
| tall | 81.90 ± 0.30 | 68.91 ± 0.36 | 60.30 ± 0.38 | 54.53 ± 0.39 |
| rescue | 82.49 ± 0.30 | 69.80 ± 0.36 | 61.13 ± 0.38 | 55.29 ± 0.39 |
| double | 82.94 ± 0.30 | 70.39 ± 0.36 | 61.83 ± 0.38 | 55.95 ± 0.39 |
| chain | 83.50 ± 0.29 | 70.98 ± 0.36 | 62.34 ± 0.38 | 56.38 ± 0.39 |
| pairTop | 83.46 ± 0.29 | 70.65 ± 0.36 | 61.96 ± 0.38 | 55.79 ± 0.39 |
| pairs | 83.71 ± 0.29 | 71.29 ± 0.35 | 62.70 ± 0.38 | 56.72 ± 0.39 |
| cap | 84.34 ± 0.29 | 71.50 ± 0.35 | 62.75 ± 0.38 | 56.68 ± 0.39 |

### Eager with 0% mistakes

| Rule | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| flat | 84.33 ± 0.29 | 68.95 ± 0.36 | 61.76 ± 0.38 | 58.00 ± 0.39 |
| open | 87.47 ± 0.26 | 77.66 ± 0.33 | 72.67 ± 0.35 | 69.73 ± 0.36 |
| top | 88.26 ± 0.25 | 78.58 ± 0.32 | 73.83 ± 0.34 | 70.98 ± 0.36 |
| tall | 88.40 ± 0.25 | 79.06 ± 0.32 | 74.37 ± 0.34 | 71.48 ± 0.35 |
| rescue | 88.82 ± 0.25 | 79.67 ± 0.32 | 74.93 ± 0.34 | 71.96 ± 0.35 |
| double | 89.04 ± 0.25 | 80.02 ± 0.31 | 75.31 ± 0.34 | 72.32 ± 0.35 |
| chain | 89.31 ± 0.24 | 80.29 ± 0.31 | 75.57 ± 0.34 | 72.55 ± 0.35 |
| pairTop | 89.35 ± 0.24 | 80.10 ± 0.31 | 75.29 ± 0.34 | 72.29 ± 0.35 |
| pairs | 89.46 ± 0.24 | 80.52 ± 0.31 | 75.82 ± 0.34 | 72.77 ± 0.35 |
| cap | 89.69 ± 0.24 | 80.27 ± 0.31 | 75.51 ± 0.34 | 72.50 ± 0.35 |

### Eager with 10% mistakes

| Rule | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| flat | 88.09 ± 0.26 | 73.93 ± 0.34 | 66.12 ± 0.37 | 61.74 ± 0.38 |
| open | 90.71 ± 0.23 | 82.06 ± 0.30 | 76.95 ± 0.33 | 73.87 ± 0.34 |
| top | 91.35 ± 0.22 | 83.00 ± 0.30 | 78.07 ± 0.32 | 75.05 ± 0.34 |
| tall | 91.46 ± 0.22 | 83.41 ± 0.29 | 78.58 ± 0.32 | 75.55 ± 0.34 |
| rescue | 91.78 ± 0.22 | 83.95 ± 0.29 | 79.15 ± 0.32 | 76.07 ± 0.33 |
| double | 91.93 ± 0.22 | 84.28 ± 0.29 | 79.49 ± 0.32 | 76.44 ± 0.33 |
| chain | 92.19 ± 0.21 | 84.54 ± 0.28 | 79.73 ± 0.32 | 76.65 ± 0.33 |
| pairTop | 92.23 ± 0.21 | 84.38 ± 0.29 | 79.45 ± 0.32 | 76.36 ± 0.33 |
| pairs | 92.32 ± 0.21 | 84.74 ± 0.28 | 79.93 ± 0.31 | 76.84 ± 0.33 |
| cap | 92.51 ± 0.21 | 84.47 ± 0.29 | 79.61 ± 0.32 | 76.54 ± 0.33 |

### Field with 0% mistakes

| Rule | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| flat | 40.94 ± 0.39 | 22.65 ± 0.33 | 14.98 ± 0.28 | 10.97 ± 0.25 |
| open | 46.92 ± 0.39 | 30.84 ± 0.36 | 23.04 ± 0.33 | 18.35 ± 0.30 |
| top | 48.56 ± 0.39 | 32.02 ± 0.36 | 23.91 ± 0.33 | 19.05 ± 0.31 |
| tall | 49.42 ± 0.39 | 33.15 ± 0.37 | 25.04 ± 0.34 | 20.24 ± 0.31 |
| rescue | 50.58 ± 0.39 | 34.17 ± 0.37 | 25.86 ± 0.34 | 20.89 ± 0.32 |
| double | 51.71 ± 0.39 | 35.33 ± 0.37 | 26.95 ± 0.35 | 21.82 ± 0.32 |
| chain | 52.88 ± 0.39 | 36.10 ± 0.38 | 27.50 ± 0.35 | 22.20 ± 0.32 |
| pairTop | 52.60 ± 0.39 | 35.57 ± 0.37 | 26.70 ± 0.35 | 21.25 ± 0.32 |
| pairs | 53.34 ± 0.39 | 36.55 ± 0.38 | 27.77 ± 0.35 | 22.42 ± 0.33 |
| cap | 54.09 ± 0.39 | 36.63 ± 0.38 | 27.62 ± 0.35 | 22.22 ± 0.32 |

## Direct two-player matches

The first rule receives the reported share. The second gets the rest.

| First | Second | First's share |
|---|---|---|
| open | flat | 55.98 ± 0.39 |
| top | flat | 57.68 ± 0.39 |
| tall | flat | 58.52 ± 0.39 |
| rescue | flat | 59.67 ± 0.38 |
| double | flat | 60.69 ± 0.38 |
| chain | flat | 61.93 ± 0.38 |
| pairTop | flat | 61.79 ± 0.38 |
| pairs | flat | 62.30 ± 0.38 |
| cap | flat | 63.20 ± 0.38 |
| top | open | 51.77 ± 0.39 |
| tall | open | 52.47 ± 0.39 |
| rescue | open | 53.72 ± 0.39 |
| double | open | 54.65 ± 0.39 |
| chain | open | 55.81 ± 0.39 |
| pairTop | open | 55.82 ± 0.39 |
| pairs | open | 56.32 ± 0.39 |
| cap | open | 57.36 ± 0.39 |
| tall | top | 50.85 ± 0.39 |
| rescue | top | 52.12 ± 0.39 |
| double | top | 53.23 ± 0.39 |
| chain | top | 54.39 ± 0.39 |
| pairTop | top | 54.20 ± 0.39 |
| pairs | top | 54.94 ± 0.39 |
| cap | top | 55.64 ± 0.39 |
| rescue | tall | 51.13 ± 0.39 |
| double | tall | 52.39 ± 0.39 |
| chain | tall | 53.40 ± 0.39 |
| pairTop | tall | 53.21 ± 0.39 |
| pairs | tall | 53.91 ± 0.39 |
| cap | tall | 54.80 ± 0.39 |
| double | rescue | 51.13 ± 0.39 |
| chain | rescue | 52.30 ± 0.39 |
| pairTop | rescue | 51.98 ± 0.39 |
| pairs | rescue | 52.71 ± 0.39 |
| cap | rescue | 53.63 ± 0.39 |
| chain | double | 51.11 ± 0.39 |
| pairTop | double | 50.96 ± 0.39 |
| pairs | double | 51.83 ± 0.39 |
| cap | double | 52.32 ± 0.39 |
| pairTop | chain | 49.79 ± 0.39 |
| pairs | chain | 50.49 ± 0.39 |
| cap | chain | 51.23 ± 0.39 |
| pairs | pairTop | 50.69 ± 0.39 |
| cap | pairTop | 51.33 ± 0.39 |
| cap | pairs | 50.76 ± 0.39 |

## Occasional slips

Both sides face the mix at 5% opponent mistakes. On 5% of rolls the tested player
uses the fallback for that whole roll. Change is slipped minus normal.
For full-time use of the fallback, compare the [paired differences](#what-did-the-extra-decisions-buy) above.

| Players | Rule | Fallback | Normal | Slipped | Change |
|---|---|---|---|---|---|
| 2 | tall | top | 76.28 ± 1.11 | 76.24 ± 1.11 | -0.04 ± 0.30 |
| 2 | rescue | tall | 77.34 ± 1.09 | 77.29 ± 1.09 | -0.05 ± 0.24 |
| 2 | double | rescue | 77.58 ± 1.09 | 77.54 ± 1.09 | -0.04 ± 0.28 |
| 2 | chain | double | 78.15 ± 1.08 | 78.12 ± 1.08 | -0.03 ± 0.23 |
| 2 | pairTop | top | 77.91 ± 1.08 | 77.84 ± 1.08 | -0.07 ± 0.28 |
| 2 | pairs | tall | 78.56 ± 1.07 | 78.44 ± 1.07 | -0.12 ± 0.29 |
| 2 | cap | pairs | 79.23 ± 1.06 | 79.22 ± 1.06 | -0.01 ± 0.22 |
| 3 | tall | top | 61.04 ± 1.26 | 61.03 ± 1.26 | -0.01 ± 0.34 |
| 3 | rescue | tall | 62.33 ± 1.25 | 62.27 ± 1.25 | -0.06 ± 0.23 |
| 3 | double | rescue | 63.43 ± 1.24 | 63.37 ± 1.24 | -0.06 ± 0.28 |
| 3 | chain | double | 63.84 ± 1.24 | 63.79 ± 1.24 | -0.04 ± 0.24 |
| 3 | pairTop | top | 63.40 ± 1.24 | 63.26 ± 1.24 | -0.14 ± 0.29 |
| 3 | pairs | tall | 63.81 ± 1.24 | 63.63 ± 1.24 | -0.18 ± 0.30 |
| 3 | cap | pairs | 64.31 ± 1.23 | 64.31 ± 1.23 | 0.00 ± 0.22 |
| 4 | tall | top | 51.65 ± 1.28 | 51.63 ± 1.28 | -0.02 ± 0.34 |
| 4 | rescue | tall | 52.57 ± 1.28 | 52.48 ± 1.28 | -0.08 ± 0.24 |
| 4 | double | rescue | 53.74 ± 1.28 | 53.67 ± 1.28 | -0.08 ± 0.28 |
| 4 | chain | double | 54.13 ± 1.28 | 54.11 ± 1.28 | -0.02 ± 0.22 |
| 4 | pairTop | top | 53.69 ± 1.28 | 53.54 ± 1.28 | -0.15 ± 0.28 |
| 4 | pairs | tall | 54.41 ± 1.28 | 54.28 ± 1.28 | -0.12 ± 0.27 |
| 4 | cap | pairs | 54.30 ± 1.28 | 54.31 ± 1.28 | 0.00 ± 0.20 |
| 5 | tall | top | 45.05 ± 1.28 | 44.96 ± 1.28 | -0.09 ± 0.35 |
| 5 | rescue | tall | 45.64 ± 1.28 | 45.57 ± 1.28 | -0.06 ± 0.22 |
| 5 | double | rescue | 46.25 ± 1.28 | 46.19 ± 1.28 | -0.06 ± 0.27 |
| 5 | chain | double | 46.96 ± 1.28 | 46.98 ± 1.28 | 0.02 ± 0.23 |
| 5 | pairTop | top | 46.13 ± 1.28 | 46.00 ± 1.28 | -0.13 ± 0.26 |
| 5 | pairs | tall | 47.12 ± 1.28 | 47.01 ± 1.28 | -0.10 ± 0.26 |
| 5 | cap | pairs | 46.55 ± 1.28 | 46.58 ± 1.28 | 0.03 ± 0.20 |

## Replay

```sh
./study 2 400000 7516399538623298174 > 2.csv
./study 3 400000 18142233133066336006 > 3.csv
./study 4 400000 15442505675528798061 > 4.csv
./study 5 400000 14669952077874069308 > 5.csv
```
