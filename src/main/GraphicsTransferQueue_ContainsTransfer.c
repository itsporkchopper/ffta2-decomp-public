#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#include "types.h"
extern u8 *gGraphicsTransferState;
typedef struct { u32 a, b, c, d; } Ent;
static inline BOOL eq(u32 x, u32 y) { return x == y; }
BOOL GraphicsTransferQueue_ContainsTransfer(u32 a, u32 b)
{
    s32 i;
    s32 idx;
    u8 *p = gGraphicsTransferState;
    if (p == 0) return 1;
    if (a == 0) return 0;
    idx = p[0x805];
    i = 0;
    goto c1;
b1:
    if (eq(((Ent *)p)[idx].a, a) && b == ((Ent *)p)[idx].b) return 1;
    idx = (u8)((idx + 1) % p[0x804]);
    i++;
c1:
    if (i < p[0x807]) goto b1;
    p = (u8 *)((u32)p + 8 + 0x800);
    idx = p[0x805];
    i = 0;
    goto c2;
b2:
    if (eq(((Ent *)p)[idx].a, a) && b == ((Ent *)p)[idx].b) return 1;
    idx = (u8)((idx + 1) % p[0x804]);
    i++;
c2:
    if (i < p[0x807]) goto b2;
    return 0;
}
