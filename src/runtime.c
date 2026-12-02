#include "aeon_runtime.h"
#ifdef AEON_HAVE_OPENMP
#include <omp.h>
#endif
AeonStatus aeon_parallel_for(size_t count, AeonParallelFn fn, void *ctx) {
    if (!fn) return AEON_ERR_INVALID_ARGUMENT;
#ifdef AEON_HAVE_OPENMP
#pragma omp parallel for schedule(static)
    for (size_t i = 0; i < count; ++i) fn(i, ctx);
#else
    for (size_t i = 0; i < count; ++i) fn(i, ctx);
#endif
    return AEON_OK;
}
