# RVG — Benchmark tool

The RVG benchmark tool measures the performance of the random value generators on the current system. It supports single-value, batch and safe batch generation, and allows benchmark cases to be selected by algorithm, output width and dimensionality.

## Building the benchmark

From the RVG repository root, build the benchmark using SCons:

```sh
scons benchmark
```

The default batch backend is scalar for all algorithm families. To build with AVX2 enabled for all three families:

```sh
scons benchmark simplehash_backend=avx2 mixdimhash_backend=avx2 xxh_backend=avx2
```

The three backend options can be set independently to `scalar` or `avx2`. The `simplehash_backend` option also controls SimpleHash128. AVX2 requires a processor that supports it.

To compare builds, run the same benchmark commands after building each configuration. Backend selection is made at build time, not through the benchmark command line. Not every benchmark case uses SIMD in an AVX2 build.

## Running the benchmark

Run the executable from the repository root.

Linux:

```sh
./build/benchmark/rvg_benchmark
```

Windows (PowerShell):

```powershell
.\build\benchmark\rvg_benchmark.exe
```

With no arguments, the benchmark runs the default `all` selection, which includes all stateless generator benchmarks and the checksum control benchmark. Stateful SimpleHash benchmarks are not included in this selection.

To run every registered benchmark, including the stateful cases:

```sh
./build/benchmark/rvg_benchmark '[all] [stateful]'
```

The remaining examples use the Linux executable path. The arguments are identical on Windows; use the Windows executable path shown above.

## Command-line options

```text
rvg_benchmark [--runs=N] [--iterations_exp=N] [--cpu=N] "[tags]..."
```

The options are optional and must precede the first filter group. If any command-line arguments are supplied, at least one bracketed filter group is required. Use `'[all]'` to retain the default selection when changing an option.

| Option | Default | Description |
| --- | ---: | --- |
| `--runs=N` | 10 | Number of measured repetitions per benchmark case (1–127). |
| `--iterations_exp=N` | 24 | Workload size exponent (1–30). The target number of generated values is 2^N. |
| `--cpu=N` | 0 | Zero-based index into the list of available logical CPUs. The benchmark thread is pinned to the selected CPU. |

For example, run the default selection with five repetitions and approximately one million values per case:

```sh
./build/benchmark/rvg_benchmark --runs=5 --iterations_exp=20 '[all]'
```

The workload dimensions are derived from the requested exponent:

- Stateless 1D: 2^N values.
- Stateless 2D: the square of the rounded square root of 2^N.
- Stateless 3D: the cube of the rounded cube root of 2^N.
- Stateful benchmarks: 2^N values, regardless of coordinate dimensionality.

The actual number of generated values in each workload is printed in the benchmark setup. With the default exponent of 24, the workloads contain exactly 16,777,216 values: 1D uses 16,777,216 coordinates, 2D uses a 4096 × 4096 grid, and 3D uses a 256 × 256 × 256 grid. Large exponents can require substantial memory.

## Selecting benchmarks

Benchmarks are selected using tags enclosed in square brackets. Tags are case-insensitive and separated by spaces.

All tags within a bracketed group must match (AND). Multiple bracketed groups select the union of their matches (OR). A benchmark matching more than one group is still executed only once per repetition.

Quote the filter expression to prevent the shell from interpreting square brackets or splitting tags. An empty group (`[]` or `[ ]`) is treated as `[all]`. If the combined filter matches no benchmark cases, the program prints an error and exits with a nonzero status..

### Available tags

| Category | Tags | Description |
| --- | --- | --- |
| Default selection | `all` | All stateless generator cases and the checksum control; excludes stateful cases. |
| Algorithm | `simplehash`, `mixdimhash`, `xxh` | Select an algorithm family. |
| State | `stateless`, `stateful` | Select the generator interface. |
| Output width | `32b`, `64b`, `128b` | Select the output width. |
| Dimension | `1d`–`16d` | Stateless cases support 1D–3D; stateful SimpleHash supports 1D–16D. |
| Generation | `scalar`, `batch` | Select single-value generation or batch generation. |
| Batch interface | `safe`, `nonsafe` | Select safe or regular batch generation. |
| Control | `checksum`, `control` | Select the checksum control benchmark. |

The `scalar` tag selects **single-value benchmark cases**, not the scalar batch backend. The backend used by batch cases is determined by the build configuration. The `batch` tag includes both regular and safe batch cases where available.

SimpleHash supports stateless 32-, 64- and 128-bit benchmarks and stateful 32- and 64-bit benchmarks. MixDimHash and XXH support stateless 32- and 64-bit benchmarks. Safe batch cases are registered for the stateless interfaces only.

### Examples

| Filter | Selected benchmarks |
| --- | --- |
| `'[stateless]'` | All stateless generator benchmarks, without the checksum control. |
| `'[stateful]'` | All stateful SimpleHash benchmarks. |
| `'[simplehash]'` | All SimpleHash cases, including stateful cases. |
| `'[mixdimhash 32b batch]'` | All 32-bit MixDimHash batch cases, including safe batch. |
| `'[xxh 64b 2d nonsafe batch]'` | Regular 2D XXH64 batch generation. |
| `'[stateful 32b 16d]'` | Both single-value and batch 16D stateful SimpleHash32 cases. |
| `'[stateless scalar]'` | Stateless single-value generation. |
| `'[stateless 1d nonsafe batch]'` | Regular stateless 1D batch generation for all algorithm families and widths. |
| `'[simplehash 32b] [xxh 64b]'` | SimpleHash32 or XXH64 cases. |

For example, benchmark regular stateless 1D batch generation with 20 measured repetitions on the first available logical CPU:

```sh
./build/benchmark/rvg_benchmark --runs=20 --cpu=0 '[stateless 1d nonsafe batch]'
```

## Reading the results

The benchmark prints the selected CPU index, number of runs, workload sizes and a table containing one row per measured case.

| Column | Description |
| --- | --- |
| `Benchmark` | Name of the benchmark case. |
| `ns/value` | Median elapsed time divided by the number of generated values, expressed in nanoseconds per value. Lower is better. |
| `mean` | Arithmetic mean elapsed time in milliseconds. |
| `median` | Median elapsed time in milliseconds. |
| `min` | Minimum elapsed time in milliseconds. |
| `max` | Maximum elapsed time in milliseconds. |
| `std dev` | Population standard deviation of elapsed times in milliseconds. |

Each selected benchmark case is warmed up once before its first measured repetition. Warm-up times are excluded from the results. The default seed is 534.

Generation throughput can be calculated as:

```text
values/second = 1,000,000,000 / ns/value
```

When comparing scalar and AVX2 batch performance, use the same case and workload size in both builds:

```text
AVX2 speedup = scalar batch ns/value / AVX2 batch ns/value
```

A speedup greater than 1 indicates an improvement; a value below 1 indicates that the AVX2 build was slower.

## Workload size and reproducibility

Use the same workload size, filters, CPU index and number of repetitions when comparing build configurations. Minimize unrelated system activity during measurements and record the hardware, compiler and selected backends.

Performance can vary substantially with workload size and cache residency. At the default workload size, batch output buffers alone occupy 64 MiB for 32-bit values, 128 MiB for 64-bit values and 256 MiB for 128-bit values. Smaller workloads may fit in the processor's caches and exhibit different performance characteristics.

The benchmark measures performance, not the statistical quality of the generated values.
