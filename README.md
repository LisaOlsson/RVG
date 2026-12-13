# RVG — Random Value Generators

RVG is a C++ library providing fast, deterministic, coordinate-based random-value generators and hashing utilities, primarily intended for procedural generation.

Unlike conventional stateful pseudorandom number generators, coordinate-based generators allow values to be generated independently and in arbitrary order, without maintaining a sequential generator state.

## Algorithms

| Algorithm | Output width | Version |
|---|---|---|
| SimpleHash32 | 32-bit | 1.0.0 |
| SimpleHash64 | 64-bit | 1.0.0 |
| SimpleHash128 | 128-bit | 0.1.0 |
| MixDimHash32 | 32-bit | 0.1.0 |
| MixDimHash64 | 64-bit | 0.1.0 |
| XXH32 | 32-bit | 1.0.0 |
| XXH64 | 64-bit | 1.0.0 |

RVG provides:

- Deterministic, seed-based coordinate hashing.
- Scalar and batch generation.
- Scalar and AVX2 batch implementations.
- Stateful SimpleHash variants for efficient sequential coordinate traversal.
- Benchmark and regression-test applications.

RVG is not intended for cryptographic applications.

## Example

Generate a deterministic 32-bit value from a seed and two coordinates:

```cpp
#include "rvg_simplehash.hpp"

int main()
{
    auto value = rvg::simplehash::get_32b_value_2d(12345, 10, 20);
}
```

The same seed and coordinates produce the same value for a given algorithm version.

## Building

Requirements:

- A C++23-compatible compiler with standard library support for `std::print`.
- SCons.
- An x86-64 build environment.

Build the library, benchmark and regression-test applications:

```sh
scons
```

Scalar batch implementations are selected by default.

To select AVX2 batch implementations:

```sh
scons simplehash_backend=avx2 mixdimhash_backend=avx2 xxh_backend=avx2
```

Running AVX2 implementations requires a compatible processor.

Individual build targets:

```sh
scons lib
scons benchmark
scons regression
```

## Testing

SimpleHash32 and SimpleHash64 have undergone extensive statistical and spatial quality testing, including PractRand, TestU01 and dedicated algorithm-specific tests.

Further information:

- [SimpleHash32 testing](docs/SimpleHash32-testing.md)
- [SimpleHash64 testing](docs/SimpleHash64-testing.md)

The included regression test verifies known-answer results and equivalence between selected SimpleHash implementations.

## Versioning

The library and individual algorithms are versioned independently. Algorithm major versions identify deterministic output compatibility.

Algorithms with a major version of zero should be considered experimental, and their outputs may change in future releases.

## License

Copyright © 2026 Lisa Olsson.

RVG is licensed under the PolyForm Noncommercial License 1.0.0. Commercial use requires a separate license from the copyright holder.

See [LICENSE.md](LICENSE.md) and [NOTICE](NOTICE) for details.

Website: https://www.bitsbylisa.se