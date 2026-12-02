#ifndef AEON_REASONING_H
#define AEON_REASONING_H
#include "aeon_types.h"
#include "aeon_graph.h"

/* Starter rule: transitive closure over one predicate. */
AeonStatus aeon_transitive_closure(const AeonTripleStore *input,
                                  AeonPredicateId predicate,
                                  AeonTripleStore *derived);
#endif
