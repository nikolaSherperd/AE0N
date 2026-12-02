#ifndef AEON_MEMORY_H
#define AEON_MEMORY_H
#include <stddef.h>
#include "aeon_types.h"

typedef struct {
    size_t used;
    size_t capacity;
    unsigned char *data;
} AeonArena;

AeonStatus aeon_arena_init(AeonArena *arena, size_t capacity);
void *aeon_arena_alloc(AeonArena *arena, size_t size, size_t alignment);
void aeon_arena_reset(AeonArena *arena);
void aeon_arena_destroy(AeonArena *arena);
#endif
