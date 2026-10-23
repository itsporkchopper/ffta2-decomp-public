#include "types.h"
#pragma opt_propagation off
typedef struct { u32 pad[5]; u32 f14; u16 *f18; s32 f1c; u16 *f20; } S;
extern void func_020835a4(s32 a, s32 b, u16 *c);

void func_02040d84(S *s, u8 *m)
{
    u16 *src;
    u16 *dst;
    u32 i;
    if (s == 0) {
        return;
    }
    src = s->f18;
    dst = s->f20;
    i = 0;
    goto cond;
body:
    {
        s32 v = *src++;
        s32 r = (v & 0x1f) * m[0];
        s32 g = ((v >> 5) & 0x1f) * m[1];
        s32 b = ((v >> 10) & 0x1f) * m[2];
        *dst = (u16)(g / 31) << 5 | (u16)(b / 31) << 10 | (u16)(r / 31);
        dst++;
    }
    i++;
cond:
    if (i < s->f14 >> 1) goto body;
    func_020835a4(14, s->f1c, s->f20);
}
