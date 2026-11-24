#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off

typedef struct { u8 pad[0x10]; u8 used : 1; } Ent;
typedef struct { u8 *entryBuffers[0x11]; u32 entryCounts[0x11]; } Pool;

Ent *Pool_AllocEntry(Pool *pool, u32 poolIndex)
{
    u32 i = 0;
    goto cond;
body:
    {
        Ent *entry = (Ent *)(pool->entryBuffers[poolIndex] + i * 0x14);
        if (entry->used == 0) {
            entry->used = 1;
            return entry;
        }
        i++;
    }
cond:
    if (i < pool->entryCounts[poolIndex]) goto body;
    return 0;
}
