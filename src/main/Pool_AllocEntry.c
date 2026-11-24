#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off

typedef struct { u8 pad[0x10]; u8 used : 1; } Ent;
typedef struct { u8 *p[0x11]; u32 n[0x11]; } Pool;

Ent *Pool_AllocEntry(Pool *pl, u32 idx)
{
    u32 i = 0;
    goto cond;
body:
    {
        Ent *e = (Ent *)(pl->p[idx] + i * 0x14);
        if (e->used == 0) {
            e->used = 1;
            return e;
        }
        i++;
    }
cond:
    if (i < pl->n[idx]) goto body;
    return 0;
}
