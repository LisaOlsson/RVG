variables = Variables()

variables.Add("CC", "C compiler", None)
variables.Add("CXX", "C++ compiler", None)

variables.Add(EnumVariable(
    "simplehash_backend",
    "SimpleHash public batch backend",
    "scalar",
    allowed_values=("scalar", "avx2"),
))

variables.Add(EnumVariable(
    "mixdimhash_backend",
    "MixDimHash public batch backend",
    "scalar",
    allowed_values=("scalar", "avx2"),
))

variables.Add(EnumVariable(
    "xxh_backend",
    "XXH public batch backend",
    "scalar",
    allowed_values=("scalar", "avx2"),
))


env = Environment(variables=variables)
Help(variables.GenerateHelpText(env))

root = Dir(".").abspath

env.Append(
    CPPPATH=[
        root + "/include",
        root + "/src",
    ],
)


# Compiler settings
compiler = env.subst("$CXX").lower()

if compiler == "cl" or compiler.endswith("cl.exe"):
    env.Append(
        CXXFLAGS=["/std:c++23preview", "/O2", "/EHsc"],
    )
    avx2_flags = ["/arch:AVX2"]
else:
    env.Append(
        CXXFLAGS=["-std=c++23", "-O3"],
    )
    avx2_flags = ["-mavx2"]


# Backend selection
backend_defines = {
    "scalar": None,
    "avx2": "AVX2",
}


def make_wrapper_env(prefix, backend):
    wrapper_env = env.Clone()

    backend_define = backend_defines[backend]

    if backend_define:
        wrapper_env.Append(
            CPPDEFINES=[
                f"RVG_{prefix}_BACKEND_{backend_define}"
            ],
        )

    return wrapper_env


simplehash_env = make_wrapper_env(
    "SIMPLEHASH",
    env["simplehash_backend"],
)

if env["simplehash_backend"] == "avx2":
    simplehash_env.Append(CPPDEFINES=["RVG_SIMPLEHASH128_BACKEND_AVX2"]
)

mixdimhash_env = make_wrapper_env(
    "MIXDIMHASH",
    env["mixdimhash_backend"],
)

xxh_env = make_wrapper_env(
    "XXH",
    env["xxh_backend"],
)


# Public wrapper sources
simplehash_wrapper_sources = [
    "src/simplehash/rvg_simplehash.cpp",
    "src/simplehash/rvg_simplehash128.cpp",
    "src/simplehash/rvg_stateful_simplehash.cpp",
]

mixdimhash_wrapper_sources = [
    "src/mixdimhash/rvg_mixdimhash.cpp",
]

xxh_wrapper_sources = [
    "src/xxh/rvg_xxh.cpp",
]


# Scalar and CUDA backend implementations
base_backend_sources = [
    "src/simplehash/rvg_simplehash_batch_scalar.cpp",
    "src/simplehash/rvg_simplehash128_batch_scalar.cpp",


    "src/mixdimhash/rvg_mixdimhash_batch_scalar.cpp",

    "src/xxh/rvg_xxh_batch_scalar.cpp",
]


# AVX2 backend implementations
avx2_sources = [
    "src/simplehash/rvg_simplehash_batch_avx2.cpp",
    "src/simplehash/rvg_simplehash128_batch_avx2.cpp",

    "src/mixdimhash/rvg_mixdimhash_batch_avx2.cpp",

    "src/xxh/rvg_xxh_batch_avx2.cpp",
]

common_sources = [
    "src/rvg_accessories.cpp",
    "src/num_utils.cpp",
    "src/string_utils.cpp",
]

avx2_env = env.Clone()
avx2_env.Append(CXXFLAGS=avx2_flags)


# Library objects
library_objects = (
    env.Object(common_sources)
    + simplehash_env.Object(simplehash_wrapper_sources)
    + mixdimhash_env.Object(mixdimhash_wrapper_sources)
    + xxh_env.Object(xxh_wrapper_sources)
    + env.Object(base_backend_sources)
    + avx2_env.Object(avx2_sources)
)


# RVG static library
rvg_library = env.StaticLibrary(
    target="build/lib/rvg",
    source=library_objects,
)

Alias("lib", rvg_library)


# Benchmark
benchmark_sources = [
    "src/tests/benchmark/main.cpp",
    "src/tests/benchmark/tests.cpp",
]

benchmark_sources += Glob(
    "src/tests/benchmark/simplehash/*.cpp"
)

benchmark_sources += Glob(
    "src/tests/benchmark/mixdimhash/*.cpp"
)

benchmark_sources += Glob(
    "src/tests/benchmark/xxh/*.cpp"
)

benchmark = env.Program(
    target="build/benchmark/rvg_benchmark",
    source=benchmark_sources,
    LIBS=[rvg_library],
)

Alias("benchmark", benchmark)


# Regression tests
regression_sources = [
    "src/tests/regression/regression_test.cpp",
]

regression_env = env.Clone()

if env["simplehash_backend"] == "avx2":
    regression_env.Append(
        CPPDEFINES=[("RVG_HAS_AVX2", 1)]
    )

regression = regression_env.Program(
    target="build/regression/rvg_regression_test",
    source=regression_sources,
    LIBS=[rvg_library],
)

Alias("regression", regression)

# Build both by default.
Default(rvg_library, benchmark, regression)