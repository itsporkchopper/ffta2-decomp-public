#include "types.h"
#pragma opt_strength_reduction off
#define TEXP(f, a, s, t) ((a >> 3) | (f << 26) | (s << 20) | (t << 23) | 0x20000000)
#define R(a) (*(vu32 *)(a))

extern u32 *Obj_GetChoiceIndicatorDrawInfo(void);
extern u8 *UiTexture_FindByName(const void *p);
extern u32 UiTexture_GetPaletteAddress(u8 *t, s32 z);
extern void Obj_DrawWindowFrame(void *o, s32 a);
extern void UiScrollbar_InitDrawInfo(void *a, void *o);
extern void UiScrollbar_Draw(void *a);
extern s32 Obj_GetWindowPaletteIndex();
extern const u8 gObjListWindowThreePieceOverlayDrawTextureNameStorage[];
extern const u8 gObjListWindowTwoPieceOverlayDrawTextureNameStorage[];

typedef struct {
    s32 w0;
    s16 h4;
    s16 h6;
    u8 b8;
    u8 b9;
    u16 ha;
    u16 hc;
    u8 be;
    u8 bf;
} A;

typedef struct {
    u8 p0[0x10]; s16 f10; s16 f12; u16 f14; u8 f16;
    u8 p17[0x1a8 - 0x17]; s32 f1a8;
} O;

static inline u32 PK(u32 hi, u32 lo)
{
    s16 h = (s32)hi >> 8;
    s16 l = (s32)lo >> 8;
    return (u16)l | ((u32)(u16)h << 16);
}

static inline void Tr(s32 x, s32 y, s32 z)
{
    R(0x4000470) = x;
    R(0x4000470) = y;
    R(0x4000470) = z;
}

#define ENT_BODY(B) \
        { \
            u8 *e = o + B + i * 0x28; \
            *q = 0; \
            Tr(e[1], e[2], 0); \
            R(0x4000488) = PK(*(u32 *)(e + 0x18), *(u32 *)(e + 8)); \
            R(0x400048c) = 0; \
            R(0x400048c) = 0; \
            R(0x4000488) = PK(*(u32 *)(e + 0x1c), *(u32 *)(e + 0xc)); \
            R(0x400048c) = e[6] << 16; \
            R(0x400048c) = 0; \
            R(0x4000488) = PK(*(u32 *)(e + 0x20), *(u32 *)(e + 0x10)); \
            R(0x400048c) = (((u32)e[5] << 16) >> 16) | ((u32)e[6] << 16); \
            R(0x400048c) = 0; \
            R(0x4000488) = PK(*(u32 *)(e + 0x24), *(u32 *)(e + 0x14)); \
            R(0x400048c) = e[5]; \
            R(0x400048c) = 0; \
            R(0x4000448) = 1; \
            i++; \
        }

void Obj_DrawListWindow(u8 *o)
{
    A a;
    u32 ang;
    u8 *ent;
    s32 j;
    s32 mx;
    u8 *tx;
    s32 my;
    s32 sc;
    s32 st;
    u32 *P;

    P = Obj_GetChoiceIndicatorDrawInfo();
    st = 0;
    if (*(s32 *)(o + 0x67c) == 1) {
        u32 t6;
        u32 t10;
        u32 t38;
        u32 t11;
        s32 i;
        vu32 *q;
        tx = UiTexture_FindByName(gObjListWindowThreePieceOverlayDrawTextureNameStorage);
        t6 = tx[6]; t10 = tx[0x10]; t38 = *(u32 *)(tx + 0x38); t11 = tx[0x11];
        ang = UiTexture_GetPaletteAddress(tx, 0);
        R(0x40004a8) = TEXP(t6, t38, t10, t11);
        R(0x40004a4) = 0x1b1f00c0;
        R(0x40004ac) = ang >> (4 - (t6 == 2));
        R(0x4000480) = 0x7fff;
        R(0x4000440) = 1;
        q = (vu32 *)0x4000444; *q = 0;
        sc = ((O *)o)->f1a8;
        mx = (((O *)o)->f14 >> 1) * (0x1000 - sc);
        my = (((O *)o)->f16 >> 1) * (0x1000 - sc);
        Tr((mx + (((O *)o)->f10 << 12)) >> 12, (my + (((O *)o)->f12 << 12)) >> 12, -0x190);
        R(0x4000500) = 1;
        i = 0;
        goto c1;
b1:
        ENT_BODY(0x834) q = (vu32 *)0x4000444;
c1:
        if (i < 3) goto b1;
        R(0x4000504) = 0;
        R(0x4000448) = 1;
    } else if (*(s32 *)(o + 0x67c) == 2) {
        u32 t6;
        u32 t10;
        u32 t11;
        u32 t38;
        u32 t12;
        s32 i;
        vu32 *q;
        tx = UiTexture_FindByName(gObjListWindowTwoPieceOverlayDrawTextureNameStorage);
        t6 = tx[6]; t10 = tx[0x10]; t38 = *(u32 *)(tx + 0x38); t11 = tx[0x11]; t12 = *(u16 *)(tx + 0x12);
        ang = UiTexture_GetPaletteAddress(tx, 0);
        ang += t12;
        R(0x40004a8) = TEXP(t6, t38, t10, t11);
        R(0x40004a4) = 0x1b1f00c0;
        R(0x40004ac) = ang >> (4 - (t6 == 2));
        R(0x4000480) = 0x7fff;
        R(0x4000440) = 1;
        q = (vu32 *)0x4000444; *q = 0;
        sc = ((O *)o)->f1a8;
        mx = (((O *)o)->f14 >> 1) * (0x1000 - sc);
        my = (((O *)o)->f16 >> 1) * (0x1000 - sc);
        Tr((mx + (((O *)o)->f10 << 12)) >> 12, (my + (((O *)o)->f12 << 12)) >> 12, -0x190);
        R(0x4000500) = 1;
        i = 0;
        goto c2;
b2:
        ENT_BODY(0x8ac) q = (vu32 *)0x4000444;
c2:
        if (i < 2) goto b2;
        R(0x4000504) = 0;
        R(0x4000448) = 1;
        st = 6;
    }
    Obj_DrawWindowFrame(o, 0x190);
    if (*(u16 *)(o + 0x832) == 0) return;
    R(0x4000440) = 1;
    R(0x4000444) = 0;
    Tr(((O *)o)->f10, ((O *)o)->f12, -0x12c);
    R(0x40004a8) = TEXP(P[0], P[3], P[1], P[2]);
    R(0x40004a4) = 0x1f00c0;
    R(0x40004ac) = P[4] >> (4 - (P[0] == 2));
    R(0x4000480) = 0x7fff;
    R(0x4000500) = 1;
    j = 0;
    goto cj;
bj:
    if (j == o[0x68c]) goto out;
    if (*(s32 *)(o + 0x20c) != 0 && j == o[0x264]) {
        R(0x4000470) = 0;
        R(0x4000470) = 0xe;
        R(0x4000470) = 0;
    }
    R(0x4000444) = 0;
    if (*(s32 *)(o + 0x67c) == 0) {
        s32 v;
        if (*(s32 *)(o + 0x1b0) == 0) {
            if (*(s32 *)(o + 0x684) == 0) v = 2; else v = 4;
        } else {
            if (*(s32 *)(o + 0x684) == 0) v = 0xe; else v = 0xd;
        }
        R(0x4000470) = st + 6;
        R(0x4000470) = v + ((j << 4) + 4);
        R(0x4000470) = 0;
    } else if (*(s32 *)(o + 0x67c) == 1) {
        if (j == 0) {
            R(0x4000470) = st + 6;
            R(0x4000470) = 0x12;
            R(0x4000470) = 0;
        } else {
            R(0x4000470) = st + 6;
            R(0x4000470) = (j << 4) + 0x16;
            R(0x4000470) = 0;
        }
    } else if (*(s32 *)(o + 0x67c) == 2) {
        R(0x4000470) = st + 6;
        R(0x4000470) = (j << 4) + 0x15;
        R(0x4000470) = 0;
    }
    if (j == o[0x68f] && *(s32 *)(o + 0x1a4) != 1) {
        R(0x4000488) = PK(P[0x44 / 4], P[0x24 / 4]);
        R(0x400048c) = 0;
        R(0x400048c) = 0;
        R(0x4000488) = PK(P[0x48 / 4], P[0x28 / 4]);
        R(0x400048c) = 0x80000;
        R(0x400048c) = 0;
        R(0x4000488) = PK(P[0x4c / 4], P[0x2c / 4]);
        R(0x400048c) = 0x80008;
        R(0x400048c) = 0;
        R(0x4000488) = PK(P[0x50 / 4], P[0x30 / 4]);
        R(0x400048c) = 8;
        R(0x400048c) = 0;
    } else {
        R(0x4000488) = PK(P[0x34 / 4], P[0x14 / 4]);
        R(0x400048c) = 0;
        R(0x400048c) = 0;
        R(0x4000488) = PK(P[0x38 / 4], P[0x18 / 4]);
        R(0x400048c) = 0x80000;
        R(0x400048c) = 0;
        R(0x4000488) = PK(P[0x3c / 4], P[0x1c / 4]);
        R(0x400048c) = 0x80008;
        R(0x400048c) = 0;
        R(0x4000488) = PK(P[0x40 / 4], P[0x20 / 4]);
        R(0x400048c) = 8;
        R(0x400048c) = 0;
    }
    R(0x4000448) = 1;
    j++;
cj:
    if (j < o[0x68d]) goto bj;
out:
    R(0x4000504) = 0;
    if (o[0x698] != 0) {
        UiScrollbar_InitDrawInfo(&a, o);
        a.h4 = ((O *)o)->f14 - 0xb;
        a.h6 = *(s16 *)(o + 0x904);
        a.w0 = 0;
        if (Obj_GetWindowPaletteIndex() == 0) {
            a.be = 0x2c;
            a.bf = 0x2d;
        } else {
            a.be = 0x2e;
            a.bf = 0x2f;
        }
        UiScrollbar_Draw(&a);
    }
    R(0x4000448) = 1;
}
