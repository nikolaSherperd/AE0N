#include "aeon_memory.h"
#include <stdlib.h>
#include <stdint.h>

AeonStatus aeon_arena_init(AeonArena *a, size_t capacity) {
    if (!a || capacity == 0) return AEON_ERR_INVALID_ARGUMENT;
    a->data = (unsigned char *)malloc(capacity);
    if (!a->data) return AEON_ERR_OUT_OF_MEMORY;
    a->used = 0; a->capacity = capacity;
    return AEON_OK;
}
void *aeon_arena_alloc(AeonArena *a, size_t size, size_t alignment) {
    if (!a || !a->data || alignment == 0 || (alignment & (alignment - 1))) return NULL;
    uintptr_t base = (uintptr_t)a->data;
    uintptr_t current = base + a->used;
    uintptr_t aligned = (current + alignment - 1) & ~(uintptr_t)(alignment - 1);
    size_t offset = (size_t)(aligned - base);
    if (offset > a->capacity || size > a->capacity - offset) return NULL;
    a->used = offset + size;
    return (void *)aligned;
}
void aeon_arena_reset(AeonArena *a) { if (a) a->used = 0; }
void aeon_arena_destroy(AeonArena *a) {
    if (a) { free(a->data); a->data = NULL; a->used = a->capacity = 0; }
}
