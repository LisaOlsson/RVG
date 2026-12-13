#pragma once

// Default implementations
// Define default compilation backend variant. Fallback to scalar implementation.

#if RVG_HAS_AVX2
    #define RVG_SIMPLEHASH_BACKEND_AVX2
    #define RVG_SIMPLEHASH128_BACKEND_AVX2
    #define RVG_XXH_BACKEND_AVX2
    #define RVG_MIXDIMHASH_BACKEND_AVX2
#endif

#if RVG_HAS_CUDA
//    #define RVG_SIMPLEHASH_BACKEND_CUDA
//    #define RVG_SIMPLEHASH128_BACKEND_CUDA
//    #define RVG_XXH_BACKEND_CUDA
//    #define RVG_MIXDIMHASH_BACKEND_CUDA
#endif

