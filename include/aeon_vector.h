#ifndef AEON_VECTOR_H
#define AEON_VECTOR_H
#include <stddef.h>
#include "aeon_types.h"

/* Backend-neutral vector distance primitive; GPU backends can implement this later. */
float aeon_vector_dot_f32(const float *a, const float *b, size_t dimensions);
#endif
