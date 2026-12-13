# RVG — Performance

## 1. Introduction

This document presents performance measurements of RVG 0.1.0 on two x86-64 workstations, Nyarlathotep and Cthulhu. The benchmarks compare single-value generation, scalar batch generation and AVX2 batch generation across algorithm families, output widths and coordinate dimensions.

The primary metric is nanoseconds per generated value (ns/value). Lower values indicate better performance.

## 2. Test environments

| Property | Nyarlathotep | Cthulhu |
| --- | --- | --- |
| CPU | AMD Ryzen 7 5800X | AMD Ryzen 7 1700 |
| Microarchitecture | Zen 3 | Zen 1 |
| Architecture | x86-64 | x86-64 |
| Cores / threads | 8 / 16 | 8 / 16 |
| Base frequency | 3.8 GHz | 3.0 GHz |
| Maximum boost frequency | 4.7 GHz | 3.7 GHz |
| L2 cache | 4 MiB | 4 MiB |
| L3 cache | 32 MiB | 16 MiB |
| SIMD | AVX2 | AVX2 |
| RAM | 32 GB DDR4 | 8 GB DDR4 |
| RAM transfer rate | 3200 MT/s | 1200 MT/s |
| Memory channels | Dual-channel | Single-channel |
| Operating system | Windows 11 | Ubuntu 26.04 |
| Compiler | MSVC toolset | GCC |
| Compiler version | 14.5 | 15.2.0 |
| C++ standard | C++23 | C++23 |
| Optimization flags | `/O2` (MSVC) | `-O3` (GCC/Clang) |
| AVX2 compiler flag | `/arch:AVX2` (MSVC) | `-mavx2` (GCC/Clang) |
| RVG version | 0.1.0 | 0.1.0 |
| Benchmark date | 2026-12-13 | 2026-12-13 |

## 3. Benchmark methodology

### 3.1 Configuration

| Parameter | Benchmark configuration |
| --- | ---: |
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
| --- | ---: | ---: |
| 32-bit | 16,777,216 | 64 MiB |
| 64-bit | 16,777,216 | 128 MiB |
| 128-bit | 16,777,216 | 256 MiB |

These full-sized output buffers exceed the L3 cache capacity of the documented processors. Large-buffer batch results may therefore reflect memory bandwidth and cache behavior as well as generator computational throughput. They should not be interpreted as measurements of cache-resident arithmetic alone.

Previous experiments with smaller workloads have demonstrated substantial differences in generation performance. Benchmark results are therefore dependent on workload size and the relationship between the working set and the processor's cache hierarchy. Both absolute generation performance and the relative benefit of SIMD acceleration may differ when generating smaller batches.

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

Confirm that the selected filters include every intended case, particularly the stateful benchmarks. Do not assume that the default filter runs every registered benchmark.

### 3.4 Performance calculations

- **ns/value** = median elapsed time in nanoseconds / number of generated values.
- **Values/second** = 1,000,000,000 / ns/value.
- **AVX2 speedup** = scalar batch ns/value / AVX2 batch ns/value.

AVX2 speedup is measured relative to the scalar **batch** implementation, rather than single-value generation, to distinguish the benefit of SIMD from the benefit of batching.

Benchmark implementation references: [`include/tests/test.hpp`](../include/tests/test.hpp), [`src/tests/benchmark/tests.cpp`](../src/tests/benchmark/tests.cpp), and [`SConstruct`](../SConstruct).

## 4. Nyarlathotep

All timings in ns/value; speedup is a ratio.

### 4.1 Stateless SimpleHash

| Algorithm | Dimension | Single-value | Scalar batch | AVX2 batch | AVX2 speedup |
| --- | --- | ---: | ---: | ---: | ---: |
| SimpleHash32 | 1D | 2.26187 | 1.28529 | 0.25332 | 5.07× |
| SimpleHash32 | 2D | 2.94064 | 1.38558 | 0.24229 | 5.72× |
| SimpleHash32 | 3D | 3.56555 | 1.41647 | 0.25536 | 5.55× |
| SimpleHash64 | 1D | 2.39618 | 1.45988 | 0.61949 | 2.36× |
| SimpleHash64 | 2D | 3.22580 | 1.48904 | 0.60185 | 2.47× |
| SimpleHash64 | 3D | 3.69202 | 1.68429 | 0.62411 | 2.70× |
| SimpleHash128 | 1D | 4.38803 | 2.84746 | 1.39138 | 2.05× |
| SimpleHash128 | 2D | 7.88080 | 2.95061 | 1.41900 | 2.08× |
| SimpleHash128 | 3D | 9.45276 | 2.97009 | 1.40708 | 2.11× |

### 4.2 Stateful SimpleHash

An AVX2 build does not necessarily mean every stateful path uses SIMD.

#### SimpleHash32

| Dimension | Single-value | Batch (scalar build) | Batch (AVX2 build) | Batch speedup |
| --- | ---: | ---: | ---: | ---: |
| 1D | 3.31978 | 1.27553 | 0.25228 | 5.06× |
| 2D | 4.28998 | 2.20349 | 2.22933 | 0.99× |
| 3D | 5.36668 | 2.47810 | 2.48945 | 1.00× |
| 4D | 6.17980 | 2.92466 | 2.92340 | 1.00× |
| 5D | 9.55073 | 3.31560 | 3.30632 | 1.00× |
| 6D | 8.05702 | 3.72351 | 3.75378 | 0.99× |
| 7D | 9.00639 | 4.33514 | 4.38850 | 0.99× |
| 8D | 10.03267 | 4.44930 | 4.49134 | 0.99× |
| 9D | 10.79809 | 4.86897 | 4.89212 | 1.00× |
| 10D | 11.72788 | 5.30701 | 5.33618 | 0.99× |
| 11D | 12.60749 | 5.71741 | 5.77190 | 0.99× |
| 12D | 13.53951 | 6.19352 | 6.22949 | 0.99× |
| 13D | 14.46157 | 6.63279 | 6.68270 | 0.99× |
| 14D | 15.28195 | 7.07915 | 7.09491 | 1.00× |
| 15D | 16.26562 | 7.52464 | 7.54009 | 1.00× |
| 16D | 17.13100 | 7.96765 | 7.94642 | 1.00× |

#### SimpleHash64

| Dimension | Single-value | Batch (scalar build) | Batch (AVX2 build) | Batch speedup |
| --- | ---: | ---: | ---: | ---: |
| 1D | 3.54294 | 1.44492 | 0.60565 | 2.39× |
| 2D | 4.70021 | 2.30108 | 2.30241 | 1.00× |
| 3D | 5.57913 | 2.71032 | 2.71094 | 1.00× |
| 4D | 6.39137 | 3.09569 | 3.08693 | 1.00× |
| 5D | 7.16713 | 3.49607 | 3.44577 | 1.01× |
| 6D | 8.97938 | 3.92403 | 3.93351 | 1.00× |
| 7D | 8.86513 | 4.40265 | 4.38614 | 1.00× |
| 8D | 9.88292 | 4.69326 | 4.67859 | 1.00× |
| 9D | 10.72707 | 5.05448 | 5.06817 | 1.00× |
| 10D | 11.75170 | 5.49878 | 5.53484 | 0.99× |
| 11D | 12.59851 | 5.82176 | 5.80806 | 1.00× |
| 12D | 13.66619 | 6.23478 | 6.27689 | 0.99× |
| 13D | 14.42868 | 6.68653 | 6.67778 | 1.00× |
| 14D | 15.36173 | 7.18752 | 7.13176 | 1.01× |
| 15D | 16.62030 | 7.58986 | 7.61257 | 1.00× |
| 16D | 17.16086 | 8.05396 | 7.99933 | 1.01× |

### 4.3 MixDimHash

| Algorithm | Dimension | Single-value | Scalar batch | AVX2 batch | AVX2 speedup |
| --- | --- | ---: | ---: | ---: | ---: |
| MixDimHash32 | 1D | 1.09671 | 0.77142 | 0.24188 | 3.19× |
| MixDimHash32 | 2D | 1.38507 | 0.77074 | 0.24441 | 3.15× |
| MixDimHash32 | 3D | 1.75223 | 0.79231 | 0.24763 | 3.20× |
| MixDimHash64 | 1D | 1.32224 | 0.92271 | 0.52993 | 1.74× |
| MixDimHash64 | 2D | 1.54772 | 0.91618 | 0.51401 | 1.78× |
| MixDimHash64 | 3D | 1.77298 | 0.92694 | 0.53486 | 1.73× |

### 4.4 XXH

| Algorithm | Dimension | Single-value | Scalar batch | AVX2 batch | AVX2 speedup |
| --- | --- | ---: | ---: | ---: | ---: |
| XXH32 | 1D | 1.53913 | 0.82337 | 0.24646 | 3.34× |
| XXH32 | 2D | 1.82033 | 1.51813 | 0.25123 | 6.04× |
| XXH32 | 3D | 2.20013 | 1.68892 | 0.30289 | 5.58× |
| XXH64 | 1D | 1.75976 | 1.74392 | 1.01534 | 1.72× |
| XXH64 | 2D | 2.78707 | 2.25640 | 1.36568 | 1.65× |
| XXH64 | 3D | 3.43250 | 2.65543 | 1.72717 | 1.54× |

## 5. Cthulhu

All timings in ns/value; speedup is a ratio.

### 5.1 Stateless SimpleHash

| Algorithm | Dimension | Single-value | Scalar batch | AVX2 batch | AVX2 speedup |
| --- | --- | ---: | ---: | ---: | ---: |
| SimpleHash32 | 1D | 3.34913 | 1.51522 | 0.66753 | 2.27× |
| SimpleHash32 | 2D | 4.03336 | 1.61990 | 0.69957 | 2.32× |
| SimpleHash32 | 3D | 4.79675 | 1.84458 | 0.73209 | 2.52× |
| SimpleHash64 | 1D | 3.87337 | 2.10964 | 2.03854 | 1.03× |
| SimpleHash64 | 2D | 4.75604 | 2.12344 | 2.04248 | 1.04× |
| SimpleHash64 | 3D | 5.47700 | 2.19416 | 2.14846 | 1.02× |
| SimpleHash128 | 1D | 9.81228 | 6.13446 | 4.67908 | 1.31× |
| SimpleHash128 | 2D | 14.77558 | 6.16392 | 4.67130 | 1.32× |
| SimpleHash128 | 3D | 19.70027 | 6.32420 | 4.78863 | 1.32× |

### 5.2 Stateful SimpleHash

An AVX2 build does not necessarily mean every stateful path uses SIMD.

#### SimpleHash32

| Dimension | Single-value | Batch (scalar build) | Batch (AVX2 build) | Batch speedup |
| --- | ---: | ---: | ---: | ---: |
| 1D | 4.90338 | 1.50180 | 0.67438 | 2.23× |
| 2D | 6.09019 | 3.02181 | 3.04793 | 0.99× |
| 3D | 7.06048 | 3.26499 | 3.30627 | 0.99× |
| 4D | 7.90263 | 3.47265 | 3.48183 | 1.00× |
| 5D | 8.97174 | 3.62817 | 3.67937 | 0.99× |
| 6D | 9.74754 | 3.84037 | 3.88259 | 0.99× |
| 7D | 10.81122 | 4.07770 | 4.10248 | 0.99× |
| 8D | 11.51442 | 4.25596 | 4.30912 | 0.99× |
| 9D | 17.82142 | 4.48865 | 4.52484 | 0.99× |
| 10D | 13.57118 | 4.73780 | 4.78129 | 0.99× |
| 11D | 14.42214 | 4.97486 | 4.94600 | 1.01× |
| 12D | 15.50464 | 5.17282 | 5.18164 | 1.00× |
| 13D | 16.17034 | 5.44640 | 5.45591 | 1.00× |
| 14D | 17.04057 | 5.63280 | 5.66501 | 0.99× |
| 15D | 18.17773 | 6.14757 | 6.20204 | 0.99× |
| 16D | 18.92333 | 6.21699 | 6.25541 | 0.99× |

#### SimpleHash64

| Dimension | Single-value | Batch (scalar build) | Batch (AVX2 build) | Batch speedup |
| --- | ---: | ---: | ---: | ---: |
| 1D | 5.18517 | 2.09283 | 2.06632 | 1.01× |
| 2D | 6.20264 | 2.99713 | 3.04834 | 0.98× |
| 3D | 7.38442 | 3.20011 | 3.20776 | 1.00× |
| 4D | 8.48420 | 3.37618 | 3.43041 | 0.98× |
| 5D | 9.25006 | 3.64907 | 3.61101 | 1.01× |
| 6D | 10.42949 | 3.79847 | 3.80443 | 1.00× |
| 7D | 11.01398 | 3.97307 | 4.02082 | 0.99× |
| 8D | 12.17895 | 4.28733 | 4.30242 | 1.00× |
| 9D | 13.34170 | 4.48170 | 4.49824 | 1.00× |
| 10D | 14.11331 | 4.73460 | 4.66312 | 1.02× |
| 11D | 15.31757 | 5.02801 | 5.05571 | 0.99× |
| 12D | 15.90929 | 5.23295 | 5.15683 | 1.01× |
| 13D | 17.05872 | 5.41370 | 5.39378 | 1.00× |
| 14D | 18.15479 | 5.62057 | 5.66009 | 0.99× |
| 15D | 19.01738 | 6.23546 | 6.24910 | 1.00× |
| 16D | 20.13792 | 6.24691 | 6.21338 | 1.01× |

### 5.3 MixDimHash

| Algorithm | Dimension | Single-value | Scalar batch | AVX2 batch | AVX2 speedup |
| --- | --- | ---: | ---: | ---: | ---: |
| MixDimHash32 | 1D | 1.61606 | 0.83111 | 0.57221 | 1.45× |
| MixDimHash32 | 2D | 1.91947 | 1.05792 | 0.57175 | 1.85× |
| MixDimHash32 | 3D | 2.22343 | 1.03384 | 0.57991 | 1.78× |
| MixDimHash64 | 1D | 2.12798 | 1.46317 | 1.63221 | 0.90× |
| MixDimHash64 | 2D | 2.25423 | 1.44163 | 1.62392 | 0.89× |
| MixDimHash64 | 3D | 2.77738 | 1.43085 | 1.57959 | 0.91× |

### 5.4 XXH

| Algorithm | Dimension | Single-value | Scalar batch | AVX2 batch | AVX2 speedup |
| --- | --- | ---: | ---: | ---: | ---: |
| XXH32 | 1D | 1.87323 | 1.24012 | 0.65198 | 1.90× |
| XXH32 | 2D | 2.40941 | 1.72949 | 0.83819 | 2.06× |
| XXH32 | 3D | 3.11137 | 2.28562 | 0.97876 | 2.34× |
| XXH64 | 1D | 2.86109 | 2.06616 | 2.99173 | 0.69× |
| XXH64 | 2D | 3.59919 | 2.64840 | 3.62701 | 0.73× |
| XXH64 | 3D | 4.75587 | 3.29807 | 4.45122 | 0.74× |

## 6. Cross-platform comparison

Representative 1D batch measurements. All timings in ns/value.

| Algorithm | Backend | Nyarlathotep | Cthulhu |
| --- | --- | ---: | ---: |
| SimpleHash32 | Scalar batch | 1.28529 | 1.51522 |
| SimpleHash32 | AVX2 batch | 0.25332 | 0.66753 |
| SimpleHash64 | Scalar batch | 1.45988 | 2.10964 |
| SimpleHash64 | AVX2 batch | 0.61949 | 2.03854 |
| SimpleHash128 | Scalar batch | 2.84746 | 6.13446 |
| SimpleHash128 | AVX2 batch | 1.39138 | 4.67908 |
| MixDimHash32 | Scalar batch | 0.77142 | 0.83111 |
| MixDimHash32 | AVX2 batch | 0.24188 | 0.57221 |
| MixDimHash64 | Scalar batch | 0.92271 | 1.46317 |
| MixDimHash64 | AVX2 batch | 0.52993 | 1.63221 |
| XXH32 | Scalar batch | 0.82337 | 1.24012 |
| XXH32 | AVX2 batch | 0.24646 | 0.65198 |
| XXH64 | Scalar batch | 1.74392 | 2.06616 |
| XXH64 | AVX2 batch | 1.01534 | 2.99173 |

## 7. Performance observations

### SIMD acceleration

The performance benefit of AVX2 varies considerably between algorithm families, output widths and processor microarchitectures.

On Nyarlathotep (Zen 3), all stateless batch implementations benefit from AVX2, with speedups ranging from 1.54× to 6.04×. On Cthulhu (Zen 1), the benefits are generally smaller, and both MixDimHash64 and XXH64 perform better using their scalar implementations.

These results demonstrate that AVX2 support alone does not guarantee improved performance and illustrate the usefulness of independent backend selection for each algorithm family.

### Dimensional scaling

Stateless SimpleHash and MixDimHash exhibit relatively little dimensional scaling in batch generation compared with single-value generation. MixDimHash in particular maintains nearly constant batch generation performance across the three tested dimensions.

Stateful SimpleHash exhibits approximately linear performance scaling with dimensionality, with batch generation substantially outperforming single-value generation at higher dimensions.

Interestingly, Cthulhu outperforms Nyarlathotep in higher-dimensional stateful batch generation despite exhibiting slower single-value generation. Differences in compiler optimization may contribute to this result, although the individual effects of hardware and compiler selection have not been isolated.

### Peak generation throughput

The fastest measured batch configuration on Nyarlathotep achieves approximately 4.13 billion 32-bit values per second using MixDimHash32 with the AVX2 backend.

On Cthulhu, the fastest measured batch configuration achieves approximately 1.75 billion 32-bit values per second, also using MixDimHash32 with the AVX2 backend.

These measurements represent single-threaded generation performance.

## 8. Limitations

These measurements describe performance under specific hardware, compiler and workload conditions. Actual application performance may differ depending on workload size, memory access patterns, cache residency, CPU frequency and concurrent system activity.

The benchmarks measure generation performance, not statistical quality. For quality testing, see [SimpleHash32 testing](SimpleHash32-testing.md) and [SimpleHash64 testing](SimpleHash64-testing.md).
