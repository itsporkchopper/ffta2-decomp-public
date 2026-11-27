#include "types.h"
#pragma opt_lifetimes off

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G gAuction[];
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiTexture_DrawTexturedQuad(u32 a, void *b, u32 c, s32 flag);

typedef struct {
    u32 a;
    u32 b;
    u16 c, d, e, f, g, h, i, j, k;
    u8 l, m, n, o;
} S;

void Auction_DrawSlotAtlasCell(u8 *self, s32 x, s32 y, u32 p, s32 n)
{
    S s;
    u32 r4;
    if (*(u32 *)(gAuction[0].q + 0x4c) == 0) return;
    r4 = *(u32 *)(self + 0x44);
    MI_CpuFill8(&s, 0, 0x20);
    s.m = 0x1f;
    s.n = 0x1f;
    s.k = 0x7fff;
    s.l = 1;
    s.h = 0x20;
    s.g = (u32)n * 0x18;
    s.i = 0x18;
    s.j = 0x18;
    s.e = 0x18;
    s.f = 0x18;
    s.c = x;
    s.d = y;
    s.b = p;
    UiTexture_DrawTexturedQuad(*(u32 *)(gAuction[0].q + 0x4c), &s, r4, 1);
}
