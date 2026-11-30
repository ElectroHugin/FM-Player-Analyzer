# Harvestgreen profile: approved preparation rule

Status: the preparation rule (equal-weight isotonic fit, 4 percentage-point cutoff) was approved on 2026-11-09. On 2026-11-30 the measurements were replaced with harvestgreen22's new FM27 test; the rule itself is unchanged.

Source: harvestgreen22, "FM27 new player attribute 1-4-8-12-16-20 test" (FM-Arena, updated 2026-11-22), workbook "New Player Attribute (20261122 ver4).xlsx", sheet Home, Table 1. Source SHA-256: `42bda5e03bc298d294e5f912634784bbef56eba543d0c1e3b47e164c974436ae`.

Test setup (from the workbook and thread): a Premier League side (Hull City) with every attribute set to 12, against all 19 Premier League sides using the real home/away tactics, instructions and in-match changes of their AI managers. One attribute is changed for all outfield players at levels 1, 4, 8, 12, 16 and 20. Values below are home win-rate changes in percentage points relative to level 12 (baseline home win rate 39.4 %). About 8,550 home matches per attribute (5,700–6,270 for some low-impact attributes). The author regards home results as the more reliable ones because away win rates are close to the floor (baseline 14.2 %).

Approved rule: fit all six observations with equal-weight isotonic regression, subtract the fitted first value, then disable the entire attribute when the fitted 1→20 total is at most 4 percentage points. Keep the entire fitted curve otherwise. This is an explicit modelling choice; for comparison, the workbook's 95 % confidence half-width of the raw 1→20 difference is about ±3 pp.

Interpolate retained curves linearly between the levels. Measurements now reach 20, so there is no assumed plateau. Total weight is the fitted endpoint difference; the normalized shape carries no second weight. Role factors 1.5 / 1.2 / 1.0 remain separate DWRS choices. Hidden attributes (Pressure, Consistency, Important Matches) are measured but never weighted in the built-in profile. Goalkeepers are not covered by these measurements; the FM27 profile uses its own goalkeeper weights (see profiles-2.3.0.md).

| Attribute | Original 1 / 4 / 8 / 12 / 16 / 20 | Isotonic, baseline removed | Approved weight | 95 % CI of raw 1→20 | Treatment |
|---|---:|---:|---:|---:|---|
| Acceleration | -29.1 / -22.2 / -11.5 / 0 / 9.6 / 18.1 | 0 / 6.9 / 17.6 / 29.1 / 38.7 / 47.2 | 47.200 | ±2.6 | Retained |
| Aggression | -1.1 / -0.1 / 0.5 / 0 / 0.8 / -0.8 | 0 / 1 / 1.225 / 1.225 / 1.225 / 1.225 | 0.000 | ±3.7 | Fitted total <= 4 pp (approved modelling cutoff) |
| Agility | -7.2 / -4.3 / -0.4 / 0 / 0.9 / 1.6 | 0 / 2.9 / 6.8 / 7.2 / 8.1 / 8.8 | 8.800 | ±3 | Retained |
| Anticipation | -13.1 / -10.8 / -3.7 / 0 / 6.7 / 7.6 | 0 / 2.3 / 9.4 / 13.1 / 19.8 / 20.7 | 20.700 | ±2.9 | Retained |
| Balance | -5.8 / -7.2 / -1.1 / 0 / 2.1 / 4.8 | 0 / 0 / 5.4 / 6.5 / 8.6 / 11.3 | 11.300 | ±3 | Retained |
| Bravery | -0.4 / 1.7 / -1.4 / 0 / 3.5 / 1.3 | 0 / 0.5 / 0.5 / 0.5 / 2.8 / 2.8 | 0.000 | ±3.7 | Fitted total <= 4 pp (approved modelling cutoff) |
| Composure | -2.7 / -3.1 / -0.1 / 0 / 0.1 / 0.7 | 0 / 0 / 2.8 / 2.9 / 3 / 3.6 | 0.000 | ±3 | Fitted total <= 4 pp (approved modelling cutoff) |
| Concentration | -8.4 / -6.5 / -3.3 / 0 / 2.9 / 7.1 | 0 / 1.9 / 5.1 / 8.4 / 11.3 / 15.5 | 15.500 | ±3 | Retained |
| Consistency | -3.9 / -4.6 / 0 / 0 / 2.6 / 4.5 | 0 / 0 / 4.25 / 4.25 / 6.85 / 8.75 | 0.000 | ±3 | Hidden attribute excluded |
| Corners | — | — | 0.000 | — | Not investigated |
| Crossing | 1.1 / 1.5 / 0.8 / 0 / -2 / -1.5 | 0 / 0 / 0 / 0 / 0 / 0 | 0.000 | ±3.7 | Fitted total <= 4 pp (approved modelling cutoff) |
| Decisions | -2.3 / -1.7 / 1 / 0 / -0.1 / 2.1 | 0 / 0.6 / 2.6 / 2.6 / 2.6 / 4.4 | 4.400 | ±3 | Retained |
| Determination | -4.2 / -2.9 / -0.8 / 0 / 2.5 / 1.6 | 0 / 1.3 / 3.4 / 4.2 / 6.25 / 6.25 | 6.250 | ±3 | Retained |
| Dribbling | -6.4 / -4.2 / -2.2 / 0 / 3.4 / 5.5 | 0 / 2.2 / 4.2 / 6.4 / 9.8 / 11.9 | 11.900 | ±3 | Retained |
| Finishing | -3.9 / -4.9 / -2.5 / 0 / 3.2 / 6.7 | 0 / 0 / 1.9 / 4.4 / 7.6 / 11.1 | 11.100 | ±3.1 | Retained |
| First Touch | 1.8 / 1.4 / -0.6 / 0 / 2.2 / 1.1 | 0 / 0 / 0 / 0 / 1 / 1 | 0.000 | ±3.8 | Fitted total <= 4 pp (approved modelling cutoff) |
| Flair | 2.7 / 2.1 / 0.8 / 0 / 0.5 / -1.9 | 0 / 0 / 0 / 0 / 0 / 0 | 0.000 | ±3.4 | Fitted total <= 4 pp (approved modelling cutoff) |
| Free Kick Taking | — | — | 0.000 | — | Not investigated |
| Heading | -0.5 / -2.2 / 1.8 / 0 / 1.6 / 2.7 | 0 / 0 / 2.25 / 2.25 / 2.95 / 4.05 | 4.050 | ±3.8 | Retained |
| Important Matches | -1.9 / -2.3 / 1.2 / 0 / 1.6 / 1.1 | 0 / 0 / 2.7 / 2.7 / 3.45 / 3.45 | 0.000 | ±3 | Hidden attribute excluded |
| Jumping Reach | -11.8 / -10.5 / -5.1 / 0 / 4.3 / 11.3 | 0 / 1.3 / 6.7 / 11.8 / 16.1 / 23.1 | 23.100 | ±3 | Retained |
| Leadership | — | — | 0.000 | — | Not investigated |
| Long Shots | -3.6 / -3.6 / -4.2 / 0 / 3.7 / 3.5 | 0 / 0 / 0 / 3.8 / 7.4 / 7.4 | 7.400 | ±3 | Retained |
| Long Throws | — | — | 0.000 | — | Not investigated |
| Marking | -2.6 / 1.7 / -0.5 / 0 / -0.4 / 0.5 | 0 / 2.8 / 2.8 / 2.8 / 2.8 / 3.1 | 0.000 | ±3.7 | Fitted total <= 4 pp (approved modelling cutoff) |
| Natural Fitness | — | — | 0.000 | — | Not investigated |
| Off the Ball | 2.8 / 1.9 / -1.5 / 0 / 0.6 / -0.1 | 0 / 0 / 0 / 0 / 0 / 0 | 0.000 | ±3.8 | Fitted total <= 4 pp (approved modelling cutoff) |
| Pace | -31.8 / -22.5 / -12.6 / 0 / 8.2 / 16.4 | 0 / 9.3 / 19.2 / 31.8 / 40 / 48.2 | 48.200 | ±2.5 | Retained |
| Passing | -0.1 / -0.7 / -1.6 / 0 / 0.4 / 0.6 | 0 / 0 / 0 / 0.8 / 1.2 / 1.4 | 0.000 | ±3.7 | Fitted total <= 4 pp (approved modelling cutoff) |
| Penalty Taking | — | — | 0.000 | — | Not investigated |
| Positioning | -1.5 / -1.6 / -0.8 / 0 / -1.8 / -0.6 | 0 / 0 / 0.683 / 0.683 / 0.683 / 0.95 | 0.000 | ±3.7 | Fitted total <= 4 pp (approved modelling cutoff) |
| Pressure | -16 / -4.9 / -2.5 / 0 / 4.3 / 4.5 | 0 / 11.1 / 13.5 / 16 / 20.3 / 20.5 | 0.000 | ±2.9 | Hidden attribute excluded |
| Stamina | -17.4 / -9.8 / -4 / 0 / 7.7 / 9.1 | 0 / 7.6 / 13.4 / 17.4 / 25.1 / 26.5 | 26.500 | ±2.9 | Retained |
| Strength | -10.9 / -9.5 / -3.5 / 0 / 6.6 / 5.7 | 0 / 1.4 / 7.4 / 10.9 / 17.05 / 17.05 | 17.050 | ±3 | Retained |
| Tackling | 0.1 / -2 / 1 / 0 / -0.1 / 0.6 | 0 / 0 / 1.25 / 1.25 / 1.25 / 1.55 | 0.000 | ±3.7 | Fitted total <= 4 pp (approved modelling cutoff) |
| Teamwork | -0.4 / 2.6 / 0.9 / 0 / 0.7 / -0.8 | 0 / 1.08 / 1.08 / 1.08 / 1.08 / 1.08 | 0.000 | ±3.7 | Fitted total <= 4 pp (approved modelling cutoff) |
| Technique | 1.3 / -0.2 / 3.7 / 0 / -0.7 / 1.3 | 0 / 0 / 0.45 / 0.45 / 0.45 / 0.75 | 0.000 | ±3.8 | Fitted total <= 4 pp (approved modelling cutoff) |
| Vision | -4.2 / 0.3 / -0.4 / 0 / 1.1 / 3 | 0 / 4.15 / 4.15 / 4.2 / 5.3 / 7.2 | 7.200 | ±3 | Retained |
| Work Rate | -11.2 / -2.6 / -1.3 / 0 / 1.6 / -0.7 | 0 / 8.6 / 9.9 / 11.2 / 11.65 / 11.65 | 11.650 | ±2.9 | Retained |

## Changes against the previous data (harvestgreen22, 2026-11-03)

- Ranking of the strong attributes is almost unchanged: Pace, Acceleration, Stamina, Jumping Reach, Anticipation, Strength, Concentration.
- Work Rate drops from 22.0 to 11.7: most of its effect comes from 1→4.
- Natural Fitness was not part of the new test and is disabled (previously 15.4).
- Crossing is now disabled (fitted total 0; previously 5.2). Decisions is now retained (4.4; previously 3.0).
- Left Foot was also measured (fitted total 5.5) but is not a DWRS attribute.
- 17 of 30 measured visible attributes are active (previously 18).

## Limitations

Measured with one own tactic (a 4-2-4/4-4-2 hybrid) and changes applied to the whole outfield; per-position effects are not measured. The author notes that the planned sample size was not reached, so small effects are noisy. The result is a relative rating contribution, never a win probability. The JSON companion preserves source rows, sample sizes, the unshifted fit and all 20 contributions.
