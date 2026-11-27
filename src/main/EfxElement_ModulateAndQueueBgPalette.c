#include "types.h"
#pragma opt_propagation off
typedef struct O { u8 pad[0x20]; u16 *f20; u16 *f24; } O;
extern void TransferQueue_Push(s32 a, s32 b, void *c, u32 d);

void EfxElement_ModulateAndQueueBgPalette(O *o, u8 *rgb)
{
    u16 *src;
    u32 i;
    u16 *dst;

    if (o == 0) return;
    src = o->f20;
    dst = o->f24;
    i = 0;
    goto cond;
body:
    {
        u16 c;
        u16 r, g, b;
        c = *src++;
        r = (s16)(c & 0x1f) * rgb[0] / 31;
        g = (s16)((c >> 5) & 0x1f) * rgb[1] / 31;
        b = (s16)((c >> 10) & 0x1f) * rgb[2] / 31;
        *dst++ = r | ((b << 10) | (g << 5));
    }
    i++;
cond:
    if (i < 0x100) goto body;
    TransferQueue_Push(0xf, 0, o->f24, 0x200);
}
