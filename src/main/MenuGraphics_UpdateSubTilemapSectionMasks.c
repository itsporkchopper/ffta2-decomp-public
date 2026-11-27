#include "types.h"
typedef struct { u8 pad[0x68]; u8 *f68; u8 pad2[0x24]; u8 *f90; } G;
extern G (gMenuGraphicsSubBg0TilemapLoadPrefix);
extern const u16 (gMenuGraphicsFirstSubTilemapSectionStartIndex[]);
extern const u16 (gMenuGraphicsFirstSubTilemapSectionWidth[]);
extern const u16 (gMenuGraphicsFirstSubTilemapSectionHeight[]);
extern s32 MenuGraphics_GetSavedSubTilemapVariant(void);
extern s32 EventScript_GetSavedEventState(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
#define T(t, o) (*(const u16 *)((const u8 *)(t) + (o)))
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
void MenuGraphics_UpdateSubTilemapSectionMasks(void)
{
    s32 z;
    s32 z1;
    s32 lim;
    const u8 *tw;
    const u8 *tc;
    s32 off;
    s32 i;
    s32 j;
    s32 k;
    u8 *b;
    u8 *dst;
    s32 m;
    u8 *a;
    a = gMenuGraphicsSubBg0TilemapLoadPrefix.f68;
    b = gMenuGraphicsSubBg0TilemapLoadPrefix.f90;
    if (a == 0 || b == 0) return;
    m = MenuGraphics_GetSavedSubTilemapVariant();
    if (m == 0) return;
    i = 0;
    lim = (m + 1) / 2;
    goto c1;
b1:
    if (i > lim - 1) {
        tc = (const u8 *)gMenuGraphicsFirstSubTilemapSectionStartIndex;
        z1 = 0;
        tw = (const u8 *)gMenuGraphicsFirstSubTilemapSectionWidth;
        off = i * 6;
        dst = (i & 1) == 0 ? a : b;
        j = 0;
        goto c2;
b2:
        MI_CpuFill8(dst + (T(tc, off) + j * 32) * 2, z1, T(tw, off) * 2);
        j++;
c2:
        if (j < T(gMenuGraphicsFirstSubTilemapSectionHeight, off)) goto b2;
    }
    i++;
c1:
    if (i < 0x14) goto b1;
    if ((m & 1) == 0) {
        if (m != 4) return;
        if (EventScript_GetSavedEventState() != 0x6e) return;
    }
    tc = (const u8 *)gMenuGraphicsFirstSubTilemapSectionWidth;
    k = (m - 1) / 2;
    if (k & 1) a = b;
    i = 0;
    dst = a;
    goto c3;
b3:
    j = z;
    goto c4;
b4:
    {
        u16 *q = (u16 *)dst + (T(gMenuGraphicsFirstSubTilemapSectionStartIndex, k * 6) + i * 32 + j);
        *q = (*q & 0xfff) | 0xf000;
        j++;
    }
c4:
    if (j < T(tc, k * 6)) goto b4;
    i++;
c3:
    z = 0;
    tw = (const u8 *)gMenuGraphicsFirstSubTilemapSectionHeight;
    if (i < T(tw, k * 6)) goto b3;
}
