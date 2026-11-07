/* Extra linker directives for the matching build. */
ENTRY(_start);
PROVIDE("_4item$picGroup" = _fbss);
/* libxml2 xmlmemory.c: its static `block` (retail names it with its address: several statics are called block) */
PROVIDE(block = block_011B1E08);
