#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off

typedef struct { u8 pad[0x10]; u8 used : 1; } Ent;
typedef struct { u8 *entryBuffers[0x11]; u32 entryCounts[0x11]; } Pool;

void Pool_FreeEntry(Pool *pool, Ent *entry)
{
    u32 i;
    u32 j;
    Ent *candidateEntry;
    if (pool == 0 || entry == 0) {
        return;
    }
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    candidateEntry = (Ent *)(pool->entryBuffers[i] + j * 0x14);
    if (candidateEntry == entry) {
        if (candidateEntry->used != 0) {
            candidateEntry->used = 0;
            return;
        }
    }
    j++;
c2:
    if (j < pool->entryCounts[i]) goto b2;
    i++;
c1:
    if (i < 0x11) goto b1;
}
