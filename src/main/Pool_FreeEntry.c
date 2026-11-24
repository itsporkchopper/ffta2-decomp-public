#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off

typedef struct { u8 pad[0x10]; u8 used : 1; } Ent;
typedef struct { u8 *p[0x11]; u32 n[0x11]; } Pool;

void Pool_FreeEntry(Pool *pl, Ent *ent)
{
    u32 i;
    u32 j;
    Ent *e;
    if (pl == 0 || ent == 0) {
        return;
    }
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    e = (Ent *)(pl->p[i] + j * 0x14);
    if (e == ent) {
        if (e->used != 0) {
            e->used = 0;
            return;
        }
    }
    j++;
c2:
    if (j < pl->n[i]) goto b2;
    i++;
c1:
    if (i < 0x11) goto b1;
}
