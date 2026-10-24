#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u8 pad[0xe]; u8 id; } O;
typedef struct { u32 f0; u32 f4; O *o; } H;
typedef struct { s32 f0; H *s[12]; } G;
extern G *data_0212eec8;
s32 func_0209137c(s32 id)
{
    s32 i;
    i = 0;
    goto cond;
body:
    {
        H *h = data_0212eec8->s[i];
        O *o;
        if ((s32)h == -1) {
            goto found;
        }
        o = h->o;
        if (id == 0x80) goto next;
        if (o->id != id) goto next;
        return -1;
    }
found:
    return i;
next:
    i++;
cond:
    if (i < 12) goto body;
    return -1;
}
