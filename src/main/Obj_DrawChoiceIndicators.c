#pragma opt_lifetimes off
#include "types.h"
extern u32 *Obj_GetChoiceIndicatorDrawInfo(void);
extern void TextObject_SetColorById(s32 h, s32 c);
extern void TextObject_SetAllGlyphPaletteOffsetsById(s32 h, s32 c);
extern s32 TextObject_GetYById(s32 h);
extern s32 TextObject_GetXById(s32 h);

#define R(a) (*(vu32 *)(a))
static inline u32 PK(u32 hi, u32 lo){ s32 h = (s32)(hi << 8) >> 16; s32 l = (s32)(lo << 8) >> 16; return (u32)(u16)l | ((u32)(u16)h << 16); }

typedef struct { u32 b : 1; } F;
typedef struct {
    u8 n; u8 pad1; u8 sel; u8 pad3; u8 pad4[4];
    s16 h[4];
    u32 fl[1];
} L;

void Obj_DrawChoiceIndicators(u8 *o, u32 a)
{
    s32 na;
    s32 hh;
    s32 x;
    u8 i;
    u32 *g;
    u32 t0, t1, t2, t3;
    g = Obj_GetChoiceIndicatorDrawInfo();
    i = 0;
    goto c1;
b1:
    {
        if (((F *)(o + 0x10))[i].b == 1) {
            TextObject_SetColorById(((s16 *)(o + 8))[i], 0x4210);
            TextObject_SetAllGlyphPaletteOffsetsById(((s16 *)(o + 8))[i], 0);
        } else {
            TextObject_SetColorById(((s16 *)(o + 8))[i], 0x7fff);
            if (i == o[2]) TextObject_SetAllGlyphPaletteOffsetsById(((s16 *)(o + 8))[i], 9);
            else TextObject_SetAllGlyphPaletteOffsetsById(((s16 *)(o + 8))[i], 0);
        }
    }
    i++;
c1:
    if (i < o[0]) goto b1;
    R(0x40004a8) = (g[3] >> 3) | (g[0] << 26) | (g[1] << 20) | (g[2] << 23) | 0x20000000;
    R(0x40004a4) = 0x1f00c0;
    R(0x40004ac) = g[4] >> (4 - (g[0] == 2));
    R(0x4000480) = 0x7fff;
    R(0x4000500) = 1;
    i = 0;
    goto c2;
b2:
    {
        hh = ((s16 *)(o + 8))[i];
        R(0x4000444) = 0;
        x = TextObject_GetYById(hh) + 4;
        R(0x4000470) = TextObject_GetXById(hh) - 0xc;
        R(0x4000470) = x;
        R(0x4000470) = -a;
        if (i == o[2]) {
            R(0x4000488) = PK(g[0x44 / 4], g[0x24 / 4]);
            R(0x400048c) = 0;
            R(0x400048c) = 0;
            R(0x4000488) = PK(g[0x48 / 4], g[0x28 / 4]);
            R(0x400048c) = 0x80000;
            R(0x400048c) = 0;
            R(0x4000488) = PK(g[0x4c / 4], g[0x2c / 4]);
            R(0x400048c) = 0x80008;
            R(0x400048c) = 0;
            R(0x4000488) = PK(g[0x50 / 4], g[0x30 / 4]);
            R(0x400048c) = 8;
            R(0x400048c) = 0;
        } else {
            R(0x4000488) = PK(g[0x34 / 4], g[0x14 / 4]);
            R(0x400048c) = 0;
            R(0x400048c) = 0;
            R(0x4000488) = PK(g[0x38 / 4], g[0x18 / 4]);
            R(0x400048c) = 0x80000;
            R(0x400048c) = 0;
            R(0x4000488) = PK(g[0x3c / 4], g[0x1c / 4]);
            R(0x400048c) = 0x80008;
            R(0x400048c) = 0;
            R(0x4000488) = PK(g[0x40 / 4], g[0x20 / 4]);
            R(0x400048c) = 8;
            R(0x400048c) = 0;
        }
        R(0x4000448) = 1;
    }
    i++;
c2:
    if (i < o[0]) goto b2;
    R(0x4000504) = 0;
}
