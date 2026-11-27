#include "types.h"

typedef struct {
    u16 a;
    u16 cnt : 10;
    u16 mid : 5;
    u16 flag : 1;
} Ent;

typedef struct N {
    u8 pad0[0xa];
    s16 fa;
    s16 fc;
    u8 padE[2];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    s32 f1c;
    u8 f20_0 : 1;
    u8 pad21[3];
    Ent e[4];
    u8 pad34[0x124 - 0x34];
    u16 f124;
    u8 f126;
} N;

extern u32 Text_GetGlyphPaletteAddress(void);

#pragma opt_strength_reduction off
void TextObject_DrawGlyphQuads(N *o)
{
    s32 i;
    s32 z;
    vu32 *p444;
    vu32 *p470;
    vu32 *p488;
    vu32 *p48c;
    vu32 *p448;
    Ent *eb;
    if (o->f20_0 == 0) return;
    if (o->f1c != 0) return;
    i = 0;
    *(vu32 *)0x40004a8 = 0x2b900000 | ((u32)o->f14 >> 3);
    p444 = (vu32 *)0x4000444;
    *(vu32 *)0x40004a4 = 0x1f0000c0 | (o->f126 << 16);
    *(vu32 *)0x4000440 = 1;
    z = i;
    *p444 = z;
    p470 = (vu32 *)0x4000470;
    {
        s32 l_fa = o->fa;
        s32 l_f10 = o->f10;
        s32 l_fc = o->fc;
        *p470 = l_fa;
        *p470 = l_fc;
        *p470 = l_f10;
    }
    *(vu32 *)0x4000480 = o->f124;
    *(vu32 *)0x4000500 = 1;
    p488 = (vu32 *)0x4000488;
    p48c = (vu32 *)0x400048c;
    p448 = (vu32 *)0x4000448;
    goto cond;
body:
    {
        Ent *e = &o->e[i];
        s32 idx = i << 16;
        if (e->cnt == 0) {
            u32 r;
            s16 x0;
            s16 x1;
            u32 v0;
            u32 v1;
            r = Text_GetGlyphPaletteAddress();
            *(vu32 *)0x40004ac = (r + (e->mid << 3)) >> 3;
            v0 = (u16)((idx << 8) >> 16) << 16;
            *p444 = z;
            *p470 = *(u8 *)e;
            v1 = (u16)(((idx + 0x10000) << 8) >> 16) << 16;
            *p470 = z;
            *p470 = z;
            *p488 = v0;
            *p48c = z;
            *p48c = z;
            *p488 = v1;
            *p48c = 0x100000;
            *p48c = z;
            *p488 = v1 | 0x100;
            *p48c = 0x100010;
            *p48c = z;
            *p488 = v0 | 0x100;
            *p48c = 0x10;
            *p48c = z;
            *p448 = 1;
        }
    }
    i++;
cond:
    if (o->e[i].flag == 1) goto body;
    *(vu32 *)0x4000504 = 0;
    *(vu32 *)0x4000448 = 1;
}
