#include "types.h"
typedef struct { void *f0; u8 *f4; u8 *f8; u32 fc; } E;
extern E gItemIconLoadSlots[];
extern s32 ItemIcon_GetBankIndex(u32 b);
extern void MI_CpuCopy8(void *dst, void *src, u32 n);
u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *a, u32 b)
{
    E *e;
    u8 r;
    u8 *p;
    u8 *q;
    s32 t;
    e = &gItemIconLoadSlots[ItemIcon_GetBankIndex(b)];
    r = 0;
    if (e->f0 != 0) return r;
    p = e->f4;
    if (p != 0 && (q = e->f8) != 0) {
        goto cond;
body:
        b = (u16)(b - 0x100);
cond:
        if (b >= 0x100) goto body;
        t = (p + ((s32)b >> 1))[4];
        if (b & 1) t = t >> 4;
        r = t & 3;
        if (a != 0) MI_CpuCopy8(q + (b << 7), a, 0x80);
    }
    return r;
}
