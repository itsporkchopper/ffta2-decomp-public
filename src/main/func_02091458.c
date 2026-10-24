#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u8 pad[0xe]; u8 id; } O;
typedef struct { u32 f0; u32 f4; O *o; } H;
typedef struct { s32 f0; H *s[12]; } G;
extern G *data_0212eec8;
BOOL func_02091458(s32 id)
{
    G *g;
    s32 i;
    i = 0;
    goto cond;
body:
    g = data_0212eec8;
    {
        H *h = g->s[i];
        if ((s32)h != -1) {
            if (id == 0xff) return 1;
            if (h->o->id == id) return 1;
        }
    }
    i++;
cond:
    if (i < 12) goto body;
    return 0;
}
