# RVG — Performance

## 1. Introduction

This document presents performance measurements of RVG 0.1.0 on two x86-64 workstations, Nyarlathotep and Cthulhu. The benchmarks compare single-value generation, scalar batch generation and AVX2 batch generation across algorithm families, output widths and coordinate dimensions.

The primary metric is nanoseconds per generated value (ns/value). Lower values indicate better performance.

## 2. Test environments

| Property | Nyarlathotep | Cthulhu |
|---|---|---|
| CPU | AMD Ryzen 7 5800X | AMD Ryzen 7 1700 (to confirm) |
| Microarchitecture | Zen 3 | Zen 1 (to confirm) |
| Architecture | x86-64 | x86-64 |
| Cores / threads | 8 / 16 | 8 / 16 |
| Base frequency | 3.8 GHz | 3.0 GHz (if Ryzen 7 1700) |
| Maximum boost frequency | 4.7 GHz | 3.7 GHz (if Ryzen 7 1700) |
| L2 cache | 4 MiB | 4 MiB (if Ryzen 7 1700) |
| L3 cache | 32 MiB | 16 MiB (if Ryzen 7 1700) |
| SIMD | AVX2 | AVX2 |
| RAM | 32 GB DDR4 | 8 GB DDR4 (last recorded) |
| RAM frequency / channels | TBD | TBD |
| Operating system | Windows 11 | Ubuntu 26.04 |
| Compiler | MSVC | TBD |
| Compiler version | TBD | TBD |
| C++ standard | C++23 | C++23 |
| Optimization flags | `/O2` (MSVC) | `-O3` (GCC/Clang) |
| AVX2 compiler flag | `/arch:AVX2` (MSVC) | `-mavx2` (GCC/Clang) |
| CPU power / frequency settings | TBD | TBD |
| RVG version | 0.1.0 | 0.1.0 |
| Benchmark date | 2026-12-13 | 2026-12-16 |

> Before publication: confirm Cthulhu's CPU and RAM, the actual compiler versions, and the settings used for each run. Listed CPU frequencies are nominal specifications, not measured frequencies during benchmarking.

## 3. Benchmark methodology

### 3.1 Configuration

The following values are the defaults in the RVG benchmark implementation. Record any overrides used for the published measurements.

| Parameter | Default |
|---|---:|
| Seed | 534 |
| 1D workload | 16,777,216 values |
| 2D workload | 4096 × 4096 |
| 3D workload | 256 × 256 × 256 |
| Total values per default workload | 2²⁴ |
| Stateful workload | 16,777,216 values |
| Measured repetitions | 10 |
| Warm-up repetitions | 1 per benchmark case |
| Default CPU index | 0 |
| Thread affinity | Enabled |
| Timing method | `std::chrono::steady_clock` |
| Primary statistic | Median |
| Primary performance metric | ns/value |
| Secondary performance metric | Values/second |
| Additional statistics | Mean, minimum, maximum, standard deviation |
| Compiler elimination prevention | Checksum and volatile sink |

The benchmark records the elapsed time for each measured invocation of its workload. The first invocation is used as a warm-up and is not included in the measured samples. The checksum returned by the workload is consumed through a volatile sink.

Whether allocation, initialization and checksum calculation are inside or outside the timed interval should be confirmed for each benchmark implementation before interpreting differences between benchmark cases.

### 3.2 Workload memory footprint

For batch workloads generating 2²⁴ values:

| Output width | Values | Output buffer size |
|---|---:|---:|
| 32-bit | 16,777,216 | 64 MiB |
| 64-bit | 16,777,216 | 128 MiB |
| 128-bit | 16,777,216 | 256 MiB |

These full-sized output buffers exceed the L3 cache capacity of the documented processors. Large-buffer batch results may therefore reflect memory and cache behavior as well as generator computational throughput. They should not be interpreted as measurements of cache-resident arithmetic alone.

### 3.3 Build configurations

Scalar:

```sh
scons simplehash_backend=scalar mixdimhash_backend=scalar xxh_backend=scalar
```

AVX2:

```sh
scons simplehash_backend=avx2 mixdimhash_backend=avx2 xxh_backend=avx2
```

Run the regression executable for each configuration before measuring performance. Use clean builds or separate checkouts to ensure that the results correspond to the intended backend.

Benchmark executable: `build/benchmark/rvg_benchmark` (`.exe` on Windows).

Actual benchmark commands and filters:

| Configuration | Nyarlathotep | Cthulhu |
|---|---|---|
| Scalar | TBD | TBD |
| AVX2 | TBD | TBD |

Confirm that the selected filters include every intended case, particularly the stateful benchmarks. Do not assume that the default filter runs every registered benchmark.

### 3.4 Performance calculations

- **ns/value** = median elapsed time in nanoseconds / number of generated values.
- **Values/second** = 1,000,000,000 / ns/value.
- **AVX2 speedup** = scalar batch ns/value / AVX2 batch ns/value.

AVX2 speedup is measured relative to the scalar **batch** implementation, rather than single-value generation, to distinguish the benefit of SIMD from the benefit of batching.

Benchmark implementation references: [`include/tests/test.hpp`](../include/tests/test.hpp), [`src/tests/benchmark/tests.cpp`](../src/tests/benchmark/tests.cpp), and [`SConstruct`](../SConstruct).

## 4. Nyarlathotep

All timings in ns/value; speedup is a ratio. Blank cells are reserved for measured results.

### 4.1 Stateless SimpleHash

| Algorithm | Dimension | Single-value | Scalar batch | AVX2 batch | AVX2 speedup |
|---|---|---:|---:|---:|---:|
| SimpleHash32 | 1D | | | | |
| SimpleHash32 | 2D | | | | |
| SimpleHash32 | 3D | | | | |
| SimpleHash64 | 1D | | | | |
| SimpleHash64 | 2D | | | | |
| SimpleHash64 | 3D | | | | |
| SimpleHash128 | 1D | | | | |
| SimpleHash128 | 2D | | | | |
| SimpleHash128 | 3D | | | | |

### 4.2 Stateful SimpleHash

Record single-value results and batch results from both build configurations. An AVX2 build does not necessarily mean every stateful path uses SIMD.

#### SimpleHash32

| Dimension | Single-value | Batch (scalar build) | Batch (AVX2 build) | Batch speedup |
|---|---:|---:|---:|---:|
| 1D | | | | |
| 2D | | | | |
| 3D | | | | |
| 4D | | | | |
| 5D | | | | |
| 6D | | | | |
| 7D | | | | |
| 8D | | | | |
| 9D | | | | |
| 10D | | | | |
| 11D | | | | |
| 12D | | | | |
| 13D | | | | |
| 14D | | | | |
| 15D | | | | |
| 16D | | | | |

#### SimpleHash64

| Dimension | Single-value | Batch (scalar build) | Batch (AVX2 build) | Batch speedup |
|---|---:|---:|---:|---:|
| 1D | | | | |
| 2D | | | | |
| 3D | | | | |
| 4D | | | | |
| 5D | | | | |
| 6D | | | | |
| 7D | | | | |
| 8D | | | | |
| 9D | | | | |
| 10D | | | | |
| 11D | | | | |
| 12D | | | | |
| 13D | | | | |
| 14D | | | | |
| 15D | | | | |
| 16D | | | | |

### 4.3 MixDimHash

| Algorithm | Dimension | Single-value | Scalar batch | AVX2 batch | AVX2 speedup |
|---|---|---:|---:|---:|---:|
| MixDimHash32 | 1D | | | | |
| MixDimHash32 | 2D | | | | |
| MixDimHash32 | 3D | | | | |
| MixDimHash64 | 1D | | | | |
| MixDimHash64 | 2D | | | | |
| MixDimHash64 | 3D | | | | |

### 4.4 XXH

| Algorithm | Dimension | Single-value | Scalar batch | AVX2 batch | AVX2 speedup |
|---|---|---:|---:|---:|---:|
| XXH32 | 1D | | | | |
| XXH32 | 2D | | | | |
| XXH32 | 3D | | | | |
| XXH64 | 1D | | | | |
| XXH64 | 2D | | | | |
| XXH64 | 3D | | | | |

### 4.5 Observations

<!-- Add observations on throughput, dimensional scaling, SIMD gains and any surprising results. -->

## 5. Cthulhu

All timings in ns/value; speedup is a ratio. Blank cells are reserved for measured results.

### 5.1 Stateless SimpleHash

| Algorithm | Dimension | Single-value | Scalar batch | AVX2 batch | AVX2 speedup |
|---|---|---:|---:|---:|---:|
| SimpleHash32 | 1D | | | | |
| SimpleHash32 | 2D | | | | |
| SimpleHash32 | 3D | | | | |
| SimpleHash64 | 1D | | | | |
| SimpleHash64 | 2D | | | | |
| SimpleHash64 | 3D | | | | |
| SimpleHash128 | 1D | | | | |
| SimpleHash128 | 2D | | | | |
| SimpleHash128 | 3D | | | | |

### 5.2 Stateful SimpleHash

Record single-value results and batch results from both build configurations. An AVX2 build does not necessarily mean every stateful path uses SIMD.

#### SimpleHash32

| Dimension | Single-value | Batch (scalar build) | Batch (AVX2 build) | Batch speedup |
|---|---:|---:|---:|---:|
| 1D | | | | |
| 2D | | | | |
| 3D | | | | |
| 4D | | | | |
| 5D | | | | |
| 6D | | | | |
| 7D | | | | |
| 8D | | | | |
| 9D | | | | |
| 10D | | | | |
| 11D | | | | |
| 12D | | | | |
| 13D | | | | |
| 14D | | | | |
| 15D | | | | |
| 16D | | | | |

#### SimpleHash64

| Dimension | Single-value | Batch (scalar build) | Batch (AVX2 build) | Batch speedup |
|---|---:|---:|---:|---:|
| 1D | | | | |
| 2D | | | | |
| 3D | | | | |
| 4D | | | | |
| 5D | | | | |
| 6D | | | | |
| 7D | | | | |
| 8D | | | | |
| 9D | | | | |
| 10D | | | | |
| 11D | | | | |
| 12D | | | | |
| 13D | | | | |
| 14D | | | | |
| 15D | | | | |
| 16D | | | | |

### 5.3 MixDimHash

| Algorithm | Dimension | Single-value | Scalar batch | AVX2 batch | AVX2 speedup |
|---|---|---:|---:|---:|---:|
| MixDimHash32 | 1D | | | | |
| MixDimHash32 | 2D | | | | |
| MixDimHash32 | 3D | | | | |
| MixDimHash64 | 1D | | | | |
| MixDimHash64 | 2D | | | | |
| MixDimHash64 | 3D | | | | |

### 5.4 XXH

| Algorithm | Dimension | Single-value | Scalar batch | AVX2 batch | AVX2 speedup |
|---|---|---:|---:|---:|---:|
| XXH32 | 1D | | | | |
| XXH32 | 2D | | | | |
| XXH32 | 3D | | | | |
| XXH64 | 1D | | | | |
| XXH64 | 2D | | | | |
| XXH64 | 3D | | | | |

### 5.5 Observations

<!-- Add observations on throughput, dimensional scaling, SIMD gains and any surprising results. -->

## 6. Cross-platform comparison

Representative 1D batch measurements. All timings in ns/value.

| Algorithm | Backend | Nyarlathotep | Cthulhu |
|---|---|---:|---:|
| SimpleHash32 | Scalar batch | | |
| SimpleHash32 | AVX2 batch | | |
| SimpleHash64 | Scalar batch | | |
| SimpleHash64 | AVX2 batch | | |
| SimpleHash128 | Scalar batch | | |
| SimpleHash128 | AVX2 batch | | |
| MixDimHash32 | Scalar batch | | |
| MixDimHash32 | AVX2 batch | | |
| MixDimHash64 | Scalar batch | | |
| MixDimHash64 | AVX2 batch | | |
| XXH32 | Scalar batch | | |
| XXH32 | AVX2 batch | | |
| XXH64 | Scalar batch | | |
| XXH64 | AVX2 batch | | |

<!-- Discuss measured differences in throughput and SIMD speedup. Avoid attributing differences solely to the CPU when compiler, OS and memory configurations also differ. -->

## 7. Limitations

These measurements describe performance under specific hardware, compiler and workload conditions. Actual application performance may differ depending on workload size, memory access patterns, cache residency, CPU frequency and concurrent system activity.

The benchmarks measure generation performance, not statistical quality. For quality testing, see [SimpleHash32 testing](SimpleHash32-testing.md) and [SimpleHash64 testing](SimpleHash64-testing.md).

## 8. Reproducibility

Record the exact source commit, compiler version, build options, benchmark arguments, workload sizes, CPU affinity and date for each measurement. Retain the original benchmark output so future measurements can be compared against the same baseline.

| Run | Source commit | Date | Regression result | Original output reference |
|---|---|---|---|---|
| Nyarlathotep — scalar | | | | |
| Nyarlathotep — AVX2 | | | | |
| Cthulhu — scalar | | | | |
| Cthulhu — AVX2 | | | | |
