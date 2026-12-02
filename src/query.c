#include "aeon_query.h"
#include <string.h>
AeonStatus aeon_query_execute(AeonDB *db, const char *query) {
    if (!db || !query) return AEON_ERR_INVALID_ARGUMENT;
    (void)db;
    if (strncmp(query, "QUERY ", 6) == 0) return AEON_ERR_UNSUPPORTED;
    return AEON_ERR_INVALID_ARGUMENT;
}
