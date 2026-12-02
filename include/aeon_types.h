#ifndef AEON_TYPES_H
#define AEON_TYPES_H

#include <stdint.h>
#include <stddef.h>

typedef uint64_t AeonEntityId;
typedef uint32_t AeonPredicateId;
typedef uint64_t AeonOffset;
typedef uint64_t AeonVersion;

#define AEON_INVALID_ENTITY_ID UINT64_C(0)
#define AEON_ABI_VERSION 1u

typedef enum {
    AEON_OK = 0,
    AEON_ERR_INVALID_ARGUMENT,
    AEON_ERR_OUT_OF_MEMORY,
    AEON_ERR_NOT_FOUND,
    AEON_ERR_IO,
    AEON_ERR_UNSUPPORTED,
    AEON_ERR_CORRUPT
} AeonStatus;

const char *aeon_status_string(AeonStatus status);

typedef struct {
    AeonEntityId subject;
    AeonPredicateId predicate;
    AeonEntityId object;
    AeonVersion version;
} AeonTriple;

#endif
