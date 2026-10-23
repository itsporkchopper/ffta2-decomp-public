#include "types.h"
extern s32 func_020634c8(u32 a);
extern s32 func_020456ec(u32 a);
extern s32 func_020635a4(u32 a);
extern s32 func_02067050(u32 a);
typedef struct { u8 p0[0x10]; u32 f10; u32 f14; u32 f18; u32 p1c; u32 f20; u16 f24; } S;

void func_020c6374(u32 *a, S *s, s32 c)
{
    if (s->f20 & 8) return;
    if (func_020634c8(a[0]) != 0) return;
    if (func_020456ec(s->f24) == 0) return;
    if (c == 0 && func_020635a4(s->f10) != 0) goto ok;
    if (func_02067050(s->f10) == 0) return;
ok:
    s->f20 |= 8;
    s->f18 = 0;
}
