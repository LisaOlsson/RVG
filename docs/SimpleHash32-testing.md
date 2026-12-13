# SimpleHash32: Statistical testing

I have spent a fair amount of time developing and testing SimpleHash32. The goal is a fast, deterministic way of generating values from integer seeds and coordinates, particularly for procedural generation. I want it to behave well when the inputs are *structured*, not just when they happen to be uniformly random.

This page summarizes what I have tested, how the test streams were constructed, and the limitations the tests have revealed. It is deliberately shorter than the complete experiment records, but I don't want to reduce months of testing to a single claim that it “passed a lot of tests”.

## Qualification results

I used **PractRand 0.96** and **TestU01 1.2.3**, as well as smaller targeted diagnostics. The release acceptance limits were fixed before the final candidate was qualified. Extended tests intentionally ran beyond those limits.

| Test stage | Completed | PASS | SUSPECT | FAIL |
| --- | ---: | ---: | ---: | ---: |
| Selected-tuple comparison evidence | 316 / 316 | 268 | 48 | 0 |
| Fresh seed7/seed13 confirmations | 66 / 66 | 33 | 33 | 0 |
| PractRand acceptance matrix | 2,367 / 2,367 | 1,828 | 539 | 0 |
| SmallCrush | 64 / 64 | 62 | 2 | 0 |
| Crush | 196 / 196 | 152 | 44 | 0 |
| Extended PractRand stress | 2,364 / 2,364 | 912 | 1,426 | 26* |
| BigCrush | 66 / 66 | 49 | 17 | 0 |

*The 26 stress FAILs are outside their frozen acceptance depths or belong to explicitly non-veto diagnostic tests. They are real observations, discussed below; they have not been reclassified as passes.*

When completed, **5,439 of 5,439 logical cases** had completed, with **zero acceptance-veto failures** and zero terminal blocked cases.

A `SUSPECT` result retains one or more statistical warnings, including warnings at earlier checkpoints. It doesn't mean that the final checkpoint was bad or that the entire battery failed. I keep those warnings in the evidence instead of clearing them when later checkpoints look better. In TestU01, the configured two-tailed warning threshold is `1e-3`, and the FAIL threshold is `1e-10`.

### Statistical warnings and SUSPECT results

A SUSPECT result does not necessarily indicate a problem. Even a perfect random source will occasionally produce unusual statistical results, and the more tests we perform, the more warnings we should expect.

For TestU01, I use a warning threshold of p < 0.001 or p > 0.999. Assuming uniformly distributed p-values, approximately **0.2% of reported statistics are expected to trigger warnings by chance**.

| Test suite | Completed | Statistics per run | Total statistics | Expected warnings | Observed |
| --- | ---: | ---: | ---: | ---: | ---: |
| SmallCrush | 64 | 15 | 960 | ~1.9 | 2 warnings |
| Crush | 196 | 144 | 28,224 | ~56.4 | 50 warnings |
| BigCrush | 62 | 160 | 9,920 | ~19.8 | 19 warnings |
| **Total** | **322** | — | **39,104** | **~78.2** | **71 warnings** |

The observed figures count individual warning statistics. SmallCrush’s two warnings occurred in two batteries; Crush’s 50 occurred in 44 batteries, and BigCrush’s 19 occurred in 17 batteries.

These are nominal expectations, not exact probabilities. The tests are not all independent, and some reported p-values have discrete or otherwise nonuniform distributions. A normal warning count is encouraging, but it does not establish that every individual warning is harmless.

### PractRand warnings

PractRand works somewhat differently. It evaluates a stream at increasing data sizes, running multiple statistical tests at each checkpoint. A warning is retained even if later checkpoints are completely clean.

This means a SUSPECT classification may represent a single unusual result early in a stream, rather than a persistent problem.

| PractRand stage | Streams | PASS | SUSPECT | FAIL |
| --- | ---: | ---: | ---: | ---: |
| Acceptance matrix | 2,364 | — | — | 0 |
| Acceptance matrix including native diagnostic panels | 2,367 | 1,828 | 539 | 0 |
| Extended stress | 2,364 | 912 | 1,426 | 26 |

In the acceptance matrix, **539 of 2,367 cases (22.8%)** retained SUSPECT classifications. In extended stress testing, **1,426 of 2,364 cases (60.3%)** were SUSPECT.

PractRand is designed to produce occasional statistical warnings even for perfectly random data. Using its nominal rate of 0.1 unusual warnings per checkpoint, and assuming independent checkpoints, the probability of encountering at least one warning is approximately 70% by 2 GiB and 78% by 16 GiB, starting at 1 MiB. Since checkpoints examine overlapping data and their results are correlated, these estimates may be higher than the actual probabilities for random data, although they are not strict upper bounds. An isolated early warning is therefore not necessarily evidence of a weakness in the algorithm.

Unlike TestU01, a simple expected percentage cannot be calculated from these counts alone. PractRand runs different tests at different depths, and successive checkpoints evaluate related data. I therefore don't interpret the percentage of SUSPECT streams as a direct measure of statistical quality.

Instead, I look at **severity, repetition, and whether an anomaly becomes stronger with increasing stream length**.

This distinction mattered during development. Some warnings disappeared at later checkpoints or failed to reproduce in fresh contexts. Others exposed genuine limitations that were investigated further.

The extended stress campaign identified 26 FAIL results outside the frozen acceptance criteria or in explicitly diagnostic contexts. These are documented separately rather than being dismissed as ordinary statistical warnings.

## What I tested

A normal random-input test is useful, but it misses a lot of the ways a coordinate hash is actually used. Adjacent coordinates, consecutive seeds, high-bit changes, regular grids and differences between related inputs can expose behavior that random sampling does not. Several families of test streams were created specifically to investigate weaknesses I discovered while developing and testing SimpleHash32.

The main acceptance matrix consists of **2,364 PractRand streams and three native diagnostic panels**. The counts below refer to logical test cases; some have verified equivalent source evidence, rather than independent fresh executions.

| Stream group | Cases | What it is intended to exercise |
| --- | ---: | --- |
| Individual physical bits and masks | 1,434 | Seed/X/Y/Z bit changes, top-bit masks, adjacent-bit masks and additional Z-bit coverage |
| Early and deep differential probes | 366 | Known difficult X31 contexts and longer seed/coordinate/selector differentials |
| Inverse-mixed common-path probes | 42 | Downstream mixing under controlled equivalent internal states |
| Structured bit-order walks | 102 | Four-corner inputs, odd strides and Gray-order sequences |
| Raw and spatial walks | 390 | Raw X and other coordinate walks, coupled seed+X and X+Y, diagonals, and 2D/3D rasters |
| Raw-Z permutation diagnostics | 30 | Finite-permutation behavior, where an IID reference is not necessarily appropriate |
| Native diagnostic panels | 3 | Avalanche, parity, joint-weight and collision checks |
| **Total** | **2,367** | |

### Input dimensions, bits and output views

The tests cover **1D (seed, X), 2D (seed, X, Y), and 3D (seed, X, Y, Z)**, including the two historically named 3D low/high Z-context variants.

I tested every applicable physical input bit, selected combinations of neighboring and high bits, and several packed low/high 8-bit and 16-bit output views. Outputs were tested in their normal bit order and, where specified, with all 32 bits reversed. The matrix also uses three fixed seed/origin panels and additional targeted panels for difficult cases.

The differential streams are especially important to me. They compare related inputs, such as changing a single seed or coordinate bit, rather than relying only on long consecutive output sequences.

### Coordinate traversals

The suite includes ordinary incrementing coordinate walks, walks that change the seed and X together, X+Y walks, diagonal traversals, Gray-order sequences, odd strides and four-corner patterns.

For spatial tests, I used **2D and 3D rasters with X changing fastest**. The raster widths are **16, 256, 257 and 1024**. These are closer to the structured access patterns I expect in terrain, textures and other procedural work than a uniformly random list of coordinates would be.

There are also inverse-mixed streams that deliberately produce equivalent internal states through different external inputs. These are useful tests of the common downstream formula, but **they are not independent proof of the new seed mixer's diffusion**.

### Test depth

Initial screening tests used shorter streams, typically **4 MiB or 128 MiB**, to identify potential weaknesses efficiently. The final qualification used a **2 GiB acceptance limit**, with some streams extended to **4, 8 or 16 GiB for deeper characterization**. Results beyond the acceptance limit were recorded separately and used to investigate limitations of the algorithm.

Some differential walks have a finite number of distinct input pairs. I stop those at their valid domain limit instead of letting the input sequence wrap and treating the repeated bytes as new evidence. The test records also keep the actual byte budget, checkpoint sequence and source identity.

Among the deeper completed results:

- **468 fresh native seed-bit differential streams**, across all 32 seed bits and the dimensional arms, reached **8 GiB without FAIL**.
- **120 raw/coupled seed-X walks** completed their configured 4-, 8- or 16-GiB depths without FAIL.
- **42 of 48 raster cases** reached their stress limits without FAIL. The other six share the same narrow-raster behavior described below.

## What the deeper tests found

The extended stress matrix produced **26 FAILs**. They did not violate the predeclared acceptance limits, but I think they are important to document rather than hide behind a pass/fail summary.

| Context | FAIL cases | First failure | Notes |
| --- | ---: | --- | --- |
| Raw-Z finite-permutation diagnostics | 18 | 512 MiB or 1 GiB | The tests deliberately expose a finite permutation to statistics expecting IID-like data |
| Width-16 2D rasters | 6 | 16 GiB | The same negative FPF deviation appears in three panels and both output directions |
| 1D inverse-mixed-seed differential | 1 | 8 GiB | Deeper common/finalizer-path anomaly |
| 3D-high X-bit1 differential | 1 | 8 GiB | Isolated deep FPF anomaly |

The **width-16 raster** result is the most systematic of these. A separate calibration using a SipHash24-based Feistel32 permutation showed a similar pattern, while a Feistel64 construction projected to 32 bits avoided FAIL through 16 GiB. That supports a **conditional-permutation / finite-population** explanation, but it is not a complete explanation of the FPF result, and the six failures remain part of the record. Wider 2D rasters and the tested 3D rasters did not show the same failure at their configured limits.

One other deep watchpoint is a **1D seed31 differential with stride 65537**, which produced a very suspicious Low1 BCFN warning at 8 GiB (tail probability around `4.9e-8`). It did not cross the FAIL threshold, and extending that exact differential beyond its distinct-pair limit would not give a valid deeper test.

Some inverse-mixed seed/Y probes retained persistent deep FPF warnings. BigCrush also showed four CollisionOver t=21 warnings indicating collision deficits; these remain a targeted watchpoint despite the ordinary overall warning count.

These tests support the selected implementation **within the stated acceptance scope**. They do not demonstrate that every possible traversal behaves like independent random data at arbitrary depth.

## Older tests and reused evidence

The final configuration was not chosen in one step. Earlier campaigns compared seed mixers, axis mixers, finalizers and reinjection variants. Some seemingly promising configurations were rejected when later differential tests exposed weaknesses.

The current campaign includes **3,556 retained or reused logical observations** at the snapshot. These are not 3,556 new independent tests. Reuse is limited to verified exact streams, equivalent internal states or exact aliases; the original verdict and provenance are preserved. When the seed mixer changed, **native seed-dependent differentials were rerun** rather than borrowed from an earlier mixer.

There is also relevant experimental work outside the final qualification totals, including a **2,124-case axis-mixer comparison**, matched seed-mixer experiments, raster reference calibrations and an alternative X/Y-reinjection investigation. Those results helped select and understand the formula, but I do **not** add tests of rejected formulas to the current candidate's PASS count.

## Scope of the claim

The statistical campaigns primarily test the selected **1D–3D output formula**. They do not automatically qualify every public API, stateful or higher-dimensional extension, SIMD backend or future implementation change. Separate implementation/oracle tests check scalar and AVX2 behavior; the exact source revision used for those checks matters.

SimpleHash32 is **not cryptographically secure**. The intended use is fast, reproducible procedural values and coordinate hashing, not passwords, authentication, security tokens or adversarial applications.

The acceptance criteria are fixed so that I can distinguish **meeting the release requirement** from **continuing to investigate deeper behavior**. If future experiments show a reproducible weakness relevant to real uses, I can evaluate that evidence and decide whether a new version is justified without rewriting the original test history.
