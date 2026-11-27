#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G gAuction;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiObj_RestoreRenderCounters(void *self);
extern void UiTexture_DrawTexturedQuad(u32 a, void *b, u32 c, s32 d);

typedef struct {
    u32 a;
    u32 b;
    u16 c, d, e, f, g, h, i, j, k;
    u8 l, m, n, o;
} S;

void Auction_DrawDecimalDigits(u8 *self, s16 x, s32 pal, u32 tile, s32 value, s32 flag)
{
    S s;
    s32 digits[16];
    u32 oam;
    s32 cnt;
    s32 idx;
    s32 base;
    s32 v;

    v = value;
    if (*(u32 *)(gAuction.q + 0x4c) == 0) return;
    cnt = 0;
    for (;;) {
        digits[cnt] = (u8)(v % 10);
        v = v / 10;
        if (v == 0) break;
        cnt++;
    }
    base = 1;
    idx = 0;
    if (flag != 0) base = 11;
    oam = *(u32 *)(self + 0x44);
    MI_CpuFill8(&s, 0, 0x20);
    s.b = tile;
    s.d = pal;
    s.m = 0x1f;
    s.n = 0x1f;
    s.k = 0x7fff;
    s.l = 1;
    s.i = 8;
    s.j = 8;
    s.e = 8;
    s.f = 8;
    do {
        s32 t = (base + digits[idx]) * 8;
        s.g = t & 0x3f;
        s.h = (t / 64) * 8;
        s.c = x;
        UiObj_RestoreRenderCounters(self);
        UiTexture_DrawTexturedQuad(*(u32 *)(gAuction.q + 0x4c), &s, oam, 1);
        x = (s16)(x - 8);
        idx++;
        cnt--;
    } while (cnt >= 0);
}
