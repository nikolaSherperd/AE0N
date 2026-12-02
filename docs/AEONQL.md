# AEONQL language direction

AEONQL is the planned native language. The initial grammar should be small,
typed and deterministic.

Illustrative future syntax:

```text
MATCH (?person)-[:WORKS_ON]->(?topic)
WHERE ?person.type = "Scientist"
RETURN ?person, ?topic
LIMIT 100;
```

The parser must produce an AST; semantic validation resolves identifiers and
types; the logical planner builds relational/graph/vector operators; the
physical planner selects indexes, execution backends and partition placement.

AEON 0.1 does not implement this grammar. `aeon_query_execute` currently
returns `AEON_ERR_UNSUPPORTED` for query-shaped input.
