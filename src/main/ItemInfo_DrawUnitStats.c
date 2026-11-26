#pragma opt_lifetimes off
#include "types.h"

typedef struct { u8 pad[0x13]; u8 b13; u8 b14; u8 b15; u8 b16; u8 b17; u8 b18; u8 b19; u8 b1a; } E;
typedef struct { u8 pad0[4]; u16 h4; u8 pad6[0xe]; u32 f14; } G;
typedef struct { u8 pad[0xc]; u8 *f0c; } T;
typedef struct { u16 a0; u16 a1; s16 b[8]; } L;

extern G gItemInfoState;
extern s32 gItemInfoDetailPanel;
extern T gItemInfoSpriteLoad;
extern s16 data_02132c14[];
extern s32 gItemInfoStatComparison;
extern s16 data_021326d8[];

extern void SubOam_ClearRange(s32 a, s32 b);
extern s32 MenuGraphics_DrawSubSprites(s32 a, void *p, s32 x, s32 y, s32 e, s32 f, s32 g, s32 h);
extern void MenuGraphics_QueueSubOam(void);
extern void ItemInfo_DrawNumber(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j, s32 k);
extern u32 Unit_GetProperty(u32 o, u32 i);
extern s32 _s32_div_f(s32 a, s32 b);
extern u32 func_0210f8ec(u32 o);
extern void ItemInfo_UploadStatTilemap(u32 a);
extern E *ItemData_GetRecord(u32 h);
extern void Unit_CalculateEquipmentStats(void *out, u32 o, u32 z);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern s32 SaveData_GetByteVariable(u32 n);
extern void Unit_SummarizeAbilityGroupLearning(u32 o, u32 id, void *out);
extern void ItemInfo_DrawSprites(u32 a);

static inline s32 valid(u32 h) { if (h != 0 && h < 0x19c) return 1; return 0; }

#define C data_02132c14

#define BLK(fld, sp0, last) \
    if (e->fld != 0) ItemInfo_DrawNumber(0, e->fld, 3, C[0x2a / 2], C[sp0 / 2], C[0xa / 2], 0, 1, last, 0, 0);

#define BUF(j, sp0) \
    ItemInfo_DrawNumber(0, l.b[j], 3, C[0x2a / 2], C[sp0 / 2], C[0xa / 2], 0, 1, -1, 0, 0);

#define DLT(j, sp0) \
    l.b[j] = d[j] - l.b[j]; \
    ItemInfo_DrawNumber(1, l.b[j], 4, (s16)(C[0x2a / 2] + C[0xa / 2] * 4), C[sp0 / 2], C[0xa / 2], 0, 1, -1, 0, 0);

void ItemInfo_DrawUnitStats(void)
{
    L l;
    E *e;
    s32 v;
    s32 w;
    u32 o;
    u32 h;
    SubOam_ClearRange(0, -1);
    v = (s16)Unit_GetProperty(gItemInfoState.f14, 7);
    ItemInfo_DrawNumber(0, v, 2, C[0xe / 2], C[0x10 / 2], C[8 / 2], 1, 1, 4, 0, 0);
    v = func_0210f8ec(gItemInfoState.f14) + 0x1d;
    MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + v * 8, 0x80, 0x60, 1, 0, -1, 0);
    { s32 t = Unit_GetProperty(gItemInfoState.f14, 0xe);
    ItemInfo_DrawNumber(0, (s16)t, 2, C[0x12 / 2], C[0x14 / 2], C[8 / 2], 0, 0, -1, 0, 0); }
    v = (s16)Unit_GetProperty(gItemInfoState.f14, 0xf);
    ItemInfo_DrawNumber(0, v, 2, C[0x16 / 2], C[0x18 / 2], C[8 / 2], 0, 0, -1, 0, 0);
    w = (s16)v * 0x45;
    MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 0x150, (s16)(w / 99 + 0x3b), 0x60, 3, 0, -1, 0);
    v = (s16)Unit_GetProperty(gItemInfoState.f14, 0x10);
    ItemInfo_UploadStatTilemap(v);
    if (gItemInfoDetailPanel == 4) goto fin;
    if (gItemInfoDetailPanel == 3) {
        e = 0;
        h = gItemInfoState.h4;
        if (valid(h)) e = ItemData_GetRecord(h);
        if (e == 0) goto fin;
        BLK(b19, 0x2e, -1)
        BLK(b1a, 0x30, -1)
        BLK(b18, 0x32, -1)
        BLK(b17, 0x34, -1)
        BLK(b13, 0x36, -1)
        BLK(b14, 0x38, -1)
        BLK(b15, 0x3a, -1)
        BLK(b16, 0x3c, -1)
        goto fin;
    }
    if (gItemInfoStatComparison != 2) {
        Unit_CalculateEquipmentStats(l.b, gItemInfoState.f14, 0);
        BUF(4, 0x2e)
        BUF(5, 0x30)
        BUF(6, 0x32)
        BUF(7, 0x34)
        BUF(0, 0x36)
        BUF(1, 0x38)
        BUF(2, 0x3a)
        BUF(3, 0x3c)
    }
    if (gItemInfoStatComparison != 1 && gItemInfoStatComparison != 3) goto not13;
    {
    s16 *d = data_021326d8;
    if (gItemInfoStatComparison == 3) MI_CpuFill8(l.b, 0, 0x10);
    DLT(4, 0x2e)
    DLT(5, 0x30)
    DLT(6, 0x32)
    DLT(7, 0x34)
    DLT(0, 0x36)
    DLT(1, 0x38)
    DLT(2, 0x3a)
    DLT(3, 0x3c)
    }
    goto fin;
not13:
    if (gItemInfoStatComparison == 2) {
        e = 0;
        h = gItemInfoState.h4;
        if (h != 0) { if (valid(h)) e = ItemData_GetRecord(h); }
        if (e == 0) goto fin;
        BLK(b19, 0x2e, 0xd)
        BLK(b1a, 0x30, 0xd)
        BLK(b18, 0x32, 0xd)
        BLK(b17, 0x34, 0xd)
        v = e->b13;
        if (gItemInfoState.h4 == 0x3f) v = (s16)(v + SaveData_GetByteVariable(5));
        if (v > 0) ItemInfo_DrawNumber(0, v, 3, C[0x2a / 2], C[0x36 / 2], C[0xa / 2], 0, 1, 0xd, 0, 0);
        v = e->b14;
        if (gItemInfoState.h4 == 0x152) v = (s16)(v + SaveData_GetByteVariable(6));
        if (v > 0) ItemInfo_DrawNumber(0, v, 3, C[0x2a / 2], C[0x38 / 2], C[0xa / 2], 0, 1, 0xd, 0, 0);
        BLK(b15, 0x3a, 0xd)
        BLK(b16, 0x3c, 0xd)
    }
fin:
    o = gItemInfoState.f14;
    Unit_SummarizeAbilityGroupLearning(o, Unit_GetProperty(o, 0xa) & 0xff, &l.a0);
    MenuGraphics_DrawSubSprites(-1, gItemInfoSpriteLoad.f0c + 0x148, (s16)(_s32_div_f(l.a0 * 0x5e, l.a1) + 0x22), 0x60, 3, 0, -1, 0);
    ItemInfo_DrawSprites(0);
    MenuGraphics_QueueSubOam();
}
