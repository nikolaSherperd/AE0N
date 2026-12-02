#ifndef AEON_RUNTIME_H
#define AEON_RUNTIME_H
#include <stddef.h>
#include "aeon_types.h"

/* Portable baseline parallel-for abstraction. OpenMP is optional. */
typedef void (*AeonParallelFn)(size_t index, void *context);
AeonStatus aeon_parallel_for(size_t count, AeonParallelFn fn, void *context);
#endif
