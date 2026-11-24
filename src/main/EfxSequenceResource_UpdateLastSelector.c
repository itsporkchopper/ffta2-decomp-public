#include "types.h"

typedef struct {
    u8 pad[0xa];
    u8 fa[11];
    u8 pad15;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 2;
    u8 n : 4;
} O;

u8 *EfxSequenceResource_UpdateLastSelector(O *o)
{
    s32 i;
    u32 last;
    if (o->n == 15) o->b1 = 0;
    i = 0;
    last = i;
    goto cond;
body:
    if (o->fa[i] != 0) last = i;
    i++;
cond:
    if (i < 0xb) goto body;
    o->n = last;
    return (u8 *)o + 0x6c;
}
