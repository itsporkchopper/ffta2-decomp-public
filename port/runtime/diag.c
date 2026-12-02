/* The rewrite's traps (port/compat/khdays_references.h). */
#include <stdio.h>
#include <stdlib.h>

#include "khdays_references.h"

unsigned int khdays_abi_trap(const char *caller, const char *callee, int ordinal)
{
    fprintf(stderr, "ABI trap: %s calls %s (call %d) with registers the C does not give "
                    "(tools/native/abi_repairs.tsv)\n", caller, callee, ordinal);
    abort();
}

void khdays_io_wide_record(khdays_ref address, unsigned int size)
{
    fprintf(stderr, "I/O: a %u-byte bit-field record written back at 0x%08x\n", size, address);
    abort();
}
