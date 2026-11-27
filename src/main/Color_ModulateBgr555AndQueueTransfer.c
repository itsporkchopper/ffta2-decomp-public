#include "types.h"
#pragma opt_propagation off
typedef struct { u32 pad[5]; u32 f14; u16 *f18; s32 f1c; u16 *f20; } S;
extern s32 TransferQueue_Push(s32 a, s32 b, u16 *c, u32 size);

void Color_ModulateBgr555AndQueueTransfer(S *s, u8 *m)
{
    u16 *src;
    u32 i;
    u16 *dst;

    if (s == 0) return;
    src = s->f18;
    dst = s->f20;
    i = 0;
    goto cond;
body:
    {
        u16 c;
        u16 r, g, b;
        c = *src++;
        {
            u32 gg = c >> 5;
            r = (s16)(c & 0x1f) * m[0] / 31;
            g = (s16)(gg & 0x1f) * m[1] / 31;
            b = (s16)((c >> 10) & 0x1f) * m[2] / 31;
        }
        *dst++ = r | ((b << 10) | (g << 5));
    }
    i++;
cond:
    if (i < s->f14 >> 1) goto body;
    TransferQueue_Push(14, s->f1c, s->f20, s->f14);
}
