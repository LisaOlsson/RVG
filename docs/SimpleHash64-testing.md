# SimpleHash64: Statistical testing

I have spent a fair amount of time developing and testing SimpleHash64. The goal is a fast, deterministic way of generating values from integer seeds and coordinates, particularly for procedural generation. I want it to behave well with structured inputs: adjacent coordinates, consecutive seeds, regular grids and differences between related inputs.

I initially focused on SimpleHash32, spending considerable time experimenting with the algorithm's structure, performance and statistical properties. SimpleHash64 builds on much of that work, so fewer exploratory experiments were needed before starting its qualification. Some of the earlier testing methods and findings could also be reused.

This page summarizes the testing of the current configuration. **Acceptance testing and the broader follow-up are complete.** The follow-up finished on **28 November 2026**.

## Acceptance results

I used **PractRand 0.96** and **TestU01 1.2.3**, together with targeted native diagnostics. The PractRand acceptance requirement for SimpleHash64 is **no FAIL through 16 GiB** on the declared stream matrix. Full SmallCrush and Crush batteries without fails are also part of acceptance.

Shorter runs were screening and intermediate extensions before acceptance. They do not define a lower acceptance depth. Testing beyond 16 GiB is additional characterization, recorded separately from the original acceptance result.

| Test stage | Completed | PASS | SUSPECT | FAIL |
| --- | ---: | ---: | ---: | ---: |
| Remaining short probes extended to 1 GiB | 54 / 54 | 21 | 33 | 0 |
| Full SmallCrush | 194 / 194 | 188 | 6 | 0 |
| Full Crush | 194 / 194 | 143 | 51 | 0 |
| PractRand acceptance through 16 GiB | 194 / 194 | 63 | 131 | 0 |
| **Completed qualification campaign** | **636 / 636** | **415** | **221** | **0** |

Every one of the **194 acceptance streams reached 16 GiB**. There were **zero acceptance failures and zero terminal blocked cases**. I ran BigCrush as the last stage of the follow-up described below.

A `SUSPECT` result retains one or more statistical warnings, including warnings at earlier checkpoints. It doesn't mean that the final checkpoint was bad or that the entire battery failed. I keep those warnings in the evidence instead of clearing them when later checkpoints look better. In TestU01, the configured two-tailed warning threshold is `1e-3`, and the FAIL threshold is `1e-10`.

### Statistical warnings and SUSPECT results

A SUSPECT result does not necessarily indicate a problem. Even a perfect random source will occasionally produce unusual statistical results, and the more tests we perform, the more warnings we should expect.

For TestU01, I use a warning threshold of p < 0.001 or p > 0.999. Assuming uniformly distributed p-values, approximately **0.2% of reported statistics are expected to trigger warnings by chance**.

| Test suite | Batteries | Statistics per battery | Total statistics | Expected warnings | Observed warning statistics |
| --- | ---: | ---: | ---: | ---: | ---: |
| SmallCrush | 194 | 15 | 2,910 | ~5.8 | 6 |
| Crush | 194 | 144 | 27,936 | ~55.9 | 56 |
| Follow-up SmallCrush | 230 | 15 | 3,450 | ~6.9 | 7 |
| Follow-up BigCrush | 230 | 160 | 36,800 | ~73.6 | 84 |
| **Total** | **848** | — | **71,096** | **~142.2** | **153** |

The observed column counts **individual warning statistics**, not suspect batteries. The original SmallCrush had six warnings in six batteries. Crush had 56 warnings in 51 batteries, with 46 batteries showing one warning and five showing two. In the follow-up, SmallCrush had seven warnings in seven batteries, and BigCrush had 84 warnings in 67 batteries.

These are nominal expectations, not exact probabilities. Related output views and input contexts are correlated, and some tests have discrete or otherwise nonuniform p-values. The overall warning count is encouraging, but it does not establish that every individual warning is harmless.

The strongest Crush warning has a smaller-tail probability of approximately **3.315e-6**, in a reversed low32 view of a 2D seed-bit0 differential, in RandomWalk1 M. The strongest BigCrush warning was CollisionOver on a reversed alternating32 view of a 1D seed-bit63 differential, with a smaller-tail probability of about **2.681e-6**. CollisionOver also produced warnings on several other streams and in both tails. No Crush or BigCrush statistic had a smaller tail below `1e-6`.

### PractRand warnings

PractRand is designed to produce occasional statistical warnings even for perfectly random data. Using its nominal rate of 0.1 unusual warnings per checkpoint and an independent Poisson approximation, the chance of seeing at least one warning is about 70% by 2 GiB and 78% by 16 GiB, starting at 1 MiB. Successive checkpoints examine overlapping data, so I use these numbers only to illustrate how often warnings can accumulate. An isolated early warning is therefore not necessarily evidence of a weakness in the algorithm.

Of the **194 acceptance streams**, 131 retained a SUSPECT classification, but **186 had completely clean final checkpoints at 16 GiB**. Thus, 123 of the 131 suspect streams finished clean while preserving earlier warnings. Across the completed acceptance logs, the reported warning rows were **201 unusual and 19 mildly suspicious**, with none labelled suspicious or stronger and no FAIL.

I do not interpret the percentage of SUSPECT streams as a direct measure of statistical quality. Instead, I look at severity, repetition across contexts, and whether a warning persists or becomes stronger with increasing depth.

## What I tested

The acceptance matrix contains **194 stream contexts**, each tested through 16 GiB and with full SmallCrush and Crush batteries. It combines the original structured-input matrix with additional lower-bit probes and fresh warning-confirmation panels.

| Stream group | Contexts | What it exercises |
| --- | ---: | --- |
| Ordinary walks and diagonals | 24 | Sequential and structured coordinate traversal |
| 2D and 3D rasters | 32 | Spatial traversal at widths 16, 256, 257 and 1024 |
| Physical bit63/62/61 differentials | 54 | High-bit changes in seeds and applicable coordinates |
| Inverse-mixed seed/Y/Z differentials | 18 | Downstream mixing under controlled internal-state differences |
| Additional bit0/31/32 differentials | 54 | Low-bit and 32-bit-half boundary behavior |
| Fresh warning-confirmation contexts | 12 | New seed/origin panels for earlier watchpoints |
| **Total** | **194** | |

### Dimensions, input bits and output views

The tests cover **1D (seed, X), 2D (seed, X, Y), and 3D (seed, X, Y, Z)**.

The 64-bit output is examined as low32, high32, alternating low/high32 words, and full64 input where specified. Reversal reverses the complete 64-bit output before extracting the requested view. Full64 and alternating32 have identical bytes but use different PractRand input modes, so they are related evidence rather than independent confirmations.

TestU01 receives 32-bit words from the selected views of the **64-bit hash**. This does not reduce the input coordinates or seed to a repeating 32-bit counter.

The initial native diagnostics also examine **all 64 applicable input bits**, with avalanche, output-bit-pair parity, whole-output parity, joint Hamming-weight and collision-related checks. These smaller diagnostics help identify structure but do not replace the serial statistical batteries.

### Structured streams and finite domains

The stream families include ordinary coordinate walks, coupled input walks, diagonals, regular rasters and XOR differences between related inputs. Differential pairs reserve the actual perturbed bit, so the same unordered pair is not counted again from its opposite endpoint.

Inverse-mixed probes use independently checked inverse seed or axis mixers to impose a chosen difference in internal state. They help test the common downstream formula; they are not independent proof of the native seed or axis mixer's diffusion.

The producers check input domains and byte budgets. Streams are not allowed to wrap and present repeated input sequences as additional evidence. The completed acceptance streams all have sufficient domain for their 16-GiB tests.

## Broader and deeper testing

I kept the same constants and formula for the follow-up. I first broadened coverage at the existing **16-GiB acceptance boundary**, then extended selected streams to **64 GiB and 256 GiB**, with BigCrush last.

| Follow-up phase | Planned depth or battery | Completed / planned | PASS | SUSPECT | FAIL |
| --- | --- | ---: | ---: | ---: | ---: |
| All physical input bits | 64 MiB screen | 10,368 / 10,368 | 5,973 | 4,395 | 0 |
| Fresh watchpoint contexts | 16 GiB | 48 / 48 | 11 | 37 | 0 |
| Expanded input and derivative coverage | 16 GiB | 11,808 / 11,808 | 3,721 | 7,889 | 198 |
| Original-matrix and boundary extensions | 64 GiB | 650 / 650 | 172 | 478 | 0 |
| Spatial and ordinary traversals | 64 GiB | 658 / 658 | 201 | 457 | 0 |
| Selected deep stress | 256 GiB | 410 / 410 | 102 | 308 | 0 |
| Fresh battery-context checks | Full SmallCrush | 230 / 230 | 223 | 7 | 0 |
| Final batteries | Full BigCrush | 230 / 230 | 163 | 67 | 0 |

All **24,402 follow-up cases** completed, with **10,566 PASS, 13,638 SUSPECT, 198 FAIL** and zero terminal blocked cases. Of these, 126 reuse exact retained source results. I count them once as follow-up cases and keep their source provenance.

The all-bit screen covers every applicable seed/X/Y/Z bit in all three dimensions, across three seed/origin/stride panels, three output views and both output directions. The expanded 16-GiB stage extends those contexts and adds mixed-state, four-corner and Gray-order tests.

The spatial stages include X-, Y- and Z-fast traversals, raster widths **16, 17, 255, 256, 257 and 1024**, and 3D height boundaries.

### Findings

The completed all-bit screen has **9,530 clean final checkpoints out of 10,368**. Ten warning rows were labelled suspicious at earlier checkpoints; none remained suspicious at the final 64-MiB checkpoint. This is useful broad screening, not a substitute for extending those streams to 16 GiB.

The 48 fresh watchpoint streams all reach 16 GiB without FAIL, and **42 finish with clean final checkpoints**. Their warnings beyond 1 GiB are all labelled unusual.

All **10,368 physical-input differential cases**, **684 four-corner cases** and **324 Gray-order differential cases** in the expanded matrix reached 16 GiB without FAIL. All **1,308** continuation and spatial streams reached 64 GiB, and all **410** stress streams reached 256 GiB without FAIL. At 256 GiB, **383** streams had clean final checkpoints. Every warning beyond 16 GiB was labelled unusual or mildly suspicious. Two warnings I still keep an eye on are the 1D X-bit5 and Gray-order 3D Z-bit32 results at 16 GiB. Neither exact stream was extended further.

The **2D seed-bit32 differential viewed through high32** was worth following. The strongest SmallCrush warning in that group was RandomWalk1 H, and its matched BigCrush battery was clean. The other SmallCrush warning in that group was Gap. The matched BigCrush battery flagged Permutation, with all its Gap results in the PASS range. Across the follow-up, six of the seven suspect SmallCrush streams were clean in BigCrush.

All **198 FAILs** came from inverse-constructed mixed-state differences at **bits 31 and 32**. Bit31 failed in 90 of 108 cases, and bit32 failed in all 108, with the earliest failure at 2 MiB. I use these streams to bypass the seed or axis mixer and exercise the common finalizer with a chosen internal difference. The pattern exposes a limitation of the finalizer under those inputs. The expanded suite's frozen rules count these as veto failures, so its recorded assessment is `REJECTED`. The deeper mixed tests covered bits 0 and 63, and the follow-up batteries covered bit63.

## Earlier tests and reused evidence

The current tuple was tested in stages. An initial **203-case pilot** included 27 native diagnostic panels, 128 short PractRand streams, 24 SmallCrush batteries and targeted HammingIndep/BirthdaySpacings checks. It completed without FAIL. A **194-case intermediate follow-up**, including extensions to 1 GiB and fresh contexts, also completed without FAIL before the final acceptance campaign.

Those shorter tests provided screening and development evidence. Their prefixes overlap the later acceptance streams, so I do not add all their outcomes together as independent acceptance tests. The broader follow-up also preserves the completed acceptance campaign as source evidence, separately from new results.

The exact tuple and source identities are retained with each campaign. Tests of older formulas or rejected candidates are not added to this configuration's PASS count.

## Scope of the claim

**SimpleHash64 has met its declared 16-GiB PractRand acceptance requirement and completed the full SmallCrush and Crush acceptance matrix without FAIL.** All **230 follow-up BigCrush batteries** also completed without FAIL.

The statistical campaigns test the selected 1D–3D output formula. They do not automatically qualify every public API, stateful or higher-dimensional extension, SIMD backend or future source change. Separate implementation/oracle tests check those behaviors, and their source revision matters.

SimpleHash64 is not intended for cryptographic use. Its purpose is fast, reproducible procedural values and coordinate hashing, rather than passwords, authentication, security tokens or adversarial applications.

The original acceptance result applies to its declared stream matrix. The broader testing gives me confidence in the seed and coordinate patterns I tested for procedural use. I also keep the mixed-state failures in the record because they show how the finalizer can behave when its inputs are deliberately chosen.
