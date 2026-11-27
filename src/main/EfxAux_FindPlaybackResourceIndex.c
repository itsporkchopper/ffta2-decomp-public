#include "types.h"

typedef struct {
    u8 pad[0x1c];
    u8 *f1c;
    u8 pad20[6];
    u8 n26;
} Obj;

#pragma opt_strength_reduction off
s32 EfxAux_FindPlaybackResourceIndex(Obj *o, s32 key)
{
    s8 i = 0;
    goto c;
b:
    if (key + 1 == o->f1c[i]) return i;
    i++;
c:
    if (i < ((volatile Obj *)o)->n26) goto b;
    return -1;
}
