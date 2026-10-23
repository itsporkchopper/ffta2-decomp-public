#include "types.h"
extern u8 *data_0212e4a4;
typedef struct { u32 a, b, c, d; } Ent;
BOOL func_020836e8(u32 a, u32 b)
{
    u8 *p = data_0212e4a4;
    s32 i;
    s32 idx;
    if (p == 0) return 1;
    if (a == 0) return 0;
    idx = p[0x805];
    i = 0;
    goto c1;
b1:
    if (((Ent *)p)[idx].a == a && b == ((Ent *)p)[idx].b) return 1;
    idx = (u8)((idx + 1) % p[0x804]);
    i++;
c1:
    if (i < ((volatile u8 *)p)[0x807]) goto b1;
    p = p + 8 + 0x800;
    idx = p[0x805];
    i = 0;
    goto c2;
b2:
    if (((Ent *)p)[idx].a == a && b == ((Ent *)p)[idx].b) return 1;
    idx = (u8)((idx + 1) % p[0x804]);
    i++;
c2:
    if (i < ((volatile u8 *)p)[0x807]) goto b2;
    return 0;
}
