#ifndef AEON_QUERY_H
#define AEON_QUERY_H
#include "aeon.h"

/* AEONQL 0.1 parser is deliberately not yet implemented. */
AeonStatus aeon_query_execute(AeonDB *db, const char *query);
#endif
