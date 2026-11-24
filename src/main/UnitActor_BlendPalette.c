#include "types.h"
extern u16 Color_ClampChannel(s32 v);
extern void UnitActor_BindPaletteOverride(void *o);
extern void (*const data_02119c98[])(s32, s32, s32, s32 *, s32 *, s32 *);
typedef struct { u8 p[0xe4]; u16 *dst; u16 *src; u16 n; } O;

void UnitActor_BlendPalette(O *o, s32 col, s32 w, s32 mode)
{
    s32 r;
    s32 r0;
    s32 tr;
    s32 g;
    u16 half;
    s32 c;
    s32 g0;
    s32 b0;
    s32 tg;
    u16 i;
    void (*fn)(s32, s32, s32, s32 *, s32 *, s32 *);
    s32 tb;
    s32 b;
    if (o->dst == 0 || o->src == 0) return;
    tr = col & 0x1f;
    tg = (col >> 5) & 0x1f;
    tb = (col >> 10) & 0x1f;
    half = (s32)o->n >> 1;
    fn = data_02119c98[mode];
    i = 0;
    goto cond;
body:
    c = o->src[i];
    r = c & 0x1f;
    g = (c >> 5) & 0x1f;
    b = (c >> 10) & 0x1f;
    r0 = r; g0 = g; b0 = b;
    fn(tr, tg, tb, &r, &g, &b);
    r = Color_ClampChannel(r0 + ((w * (r - r0)) >> 5));
    g = Color_ClampChannel(g0 + ((w * (g - g0)) >> 5));
    b = Color_ClampChannel(b0 + ((w * (b - b0)) >> 5));
    o->dst[i] = r | (g << 5) | (b << 10);
    i++;
cond:
    if (i < half) goto body;
    UnitActor_BindPaletteOverride(o);
}
