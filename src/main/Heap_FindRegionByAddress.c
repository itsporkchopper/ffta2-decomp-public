#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 startAddress; u32 sizeBytes; } N;

N *Heap_FindRegionByAddress(u32 address, N *region)
{
    goto cond;
body:
    if (address == region->startAddress) {
        return region;
    }
    region = region->next;
cond:
    if (region != 0) goto body;
    return 0;
}
