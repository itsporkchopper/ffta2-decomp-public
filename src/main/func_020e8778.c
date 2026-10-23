#include "types.h"

typedef struct O { u8 pad[0x20]; u16 *f20; u16 *f24; } O;
extern void func_020835a4(s32 a, s32 b, void *c, u32 d);

void func_020e8778(O *o, u8 *rgb)
{
    u16 *src;
    u16 *dst;
    u32 i;
    if (o == 0) return;
    src = o->f20;
    dst = o->f24;
    i = 0;
    goto cond;
body:
    {
        u16 c = *src++;
        s16 cr = c & 0x1f;
        s16 cg = (c >> 5) & 0x1f;
        s16 cb = (c >> 10) & 0x1f;
        s32 r = cr * rgb[0];
        s32 g = cg * rgb[1];
        s32 b = cb * rgb[2];
        u16 rr = r / 31;
        u16 gg = g / 31;
        u16 bb = b / 31;
        *dst++ = rr | (gg << 5) | (bb << 10);
    }
    i++;
cond:
    if (i < 0x100) goto body;
    func_020835a4(0xf, 0, o->f24, 0x200);
}
