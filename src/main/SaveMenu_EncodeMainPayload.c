#include "types.h"

#pragma opt_strength_reduction off
typedef struct { u32 a; u16 b; u8 c; } H;
extern u32 Rand_NextU32(u32 a, void *b, u32 c);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern u32 SaveMenu_CalculateBlockChecksum(void *p, u32 n);
extern void SaveMenu_SetEncodingSeed(s32 a);
extern u32 SaveMenu_NextEncodingByte(void);

void SaveMenu_EncodeMainPayload(u8 *p, void *src)
{
    H *h = (H *)p;
    u32 i;
    u8 *q;
    h->a = 0;
    h->b = 2;
    h->c = Rand_NextU32(0, src, 2);
    MI_CpuCopy8(src, p + 8, 0x3400);
    h->a = SaveMenu_CalculateBlockChecksum(p, 0x3408);
    SaveMenu_SetEncodingSeed((s8)h->c);
    q = p + 8;
    i = 0;
    goto c;
b:
    q[i] = q[i] + SaveMenu_NextEncodingByte();
    i++;
c:
    if (i < 0x3400) goto b;
}
