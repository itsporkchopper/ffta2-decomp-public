#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_propagation off
typedef struct {
    u8 pad0[6];
    u8 b6;
    u8 pad7[0x10 - 7];
    u8 b10;
    u8 b11;
    u16 h12;
    u8 pad14[0x38 - 0x14];
    u32 w38;
} T;
typedef struct {
    u16 h0;
    u16 h2;
    u16 h4;
    u16 h6;
} Q;
typedef struct {
    u8 b0;
    u8 pad1[3];
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u8 pad1c;
    u8 b1d;
    s8 b1e;
    u8 pad1f;
    u8 pad20[4];
} E;
typedef struct {
    E e[12];
    u8 b1b0;
    s8 b1b1;
} G;
extern G data_021316ec;
extern char gUnitActorStatusIconTextureKeyStorage[];
extern T *UiTexture_FindByName(char *k);
extern s32 UiTexture_GetPaletteAddress(T *t, s32 i);
extern Q *UiTexture_GetRect(T *t, s32 i);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 Map_IsInitialized(void);
extern s32 Map_GetViewPosition(s16 *a, s16 *b);
extern s32 UnitActor_GetStatusIconIndex(u32 id, u32 f4);
extern u8 UnitActor_GetStatusIconPaletteSelector(u32 id);
extern u32 UnitActor_GetRenderPositionByUnit(u32 a, s16 *o);


#define REG(a) (*(vu32 *)(a))
static inline void TC(s32 s, s32 t)
{
    REG(0x4000488) = (u32)(u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16);
}
static inline void Vtx(s16 x, s16 y, s16 z)
{
    REG(0x400048c) = (u32)(u16)x | ((u32)(u16)y << 16);
    REG(0x400048c) = (u32)(u16)z;
}
static inline void Trans(s32 x, s32 y, s32 z)
{
    REG(0x4000470) = x;
    REG(0x4000470) = y;
    REG(0x4000470) = z;
}
static inline void Scale(s32 x, s32 y, s32 z)
{
    REG(0x400046c) = x;
    REG(0x400046c) = y;
    REG(0x400046c) = z;
}
void UnitActor_DrawStatusIcons(void)
{
    s16 buf[3];
    s16 sx = 0;
    s16 sy = 0;
    T *t;
    u32 p6;
    u32 x1;
    u32 X;
    u32 Y;
    u16 A;
    u32 x0;
    u32 a;
    u32 b;
    u32 c;
    u32 h;
    u8 i;
    E *e;
    s32 id;
    Q *q;
    u32 w;
    u32 hh;
    u16 B;
    t = UiTexture_FindByName(gUnitActorStatusIconTextureKeyStorage);
    p6 = t->b6;
    a = t->b10;
    b = t->b11;
    c = t->w38;
    x0 = UiTexture_GetPaletteAddress(t, 0);
    h = t->h12;
    x1 = UiTexture_GetPaletteAddress(t, 0);
    x1 += h;
    if (DualScreen3D_IsEnabled() != 0) {
        return;
    }
    if (data_021316ec.b1b1 <= 1) {
        return;
    }
    if (Map_IsInitialized() != 0) {
        Map_GetViewPosition(&sx, &sy);
    }
    REG(0x40004a8) = (c >> 3) | (p6 << 26) | 0x40000000 | (a << 20) | (b << 23) | 0x20000000;
    REG(0x40004a4) = 0x1f0000c0 | (data_021316ec.b1b1 << 16);
    REG(0x4000500) = 1;
    REG(0x4000480) = 0x7fff;
    i = 0;
    goto cond;
body:
    {
        e = &data_021316ec.e[i];
        if (e->b0 == 0) goto next;
        if (e->f8 == 0 && e->fc == 0 && e->f10 == 0) goto next;
        id = UnitActor_GetStatusIconIndex(e->b1d, e->f4);
        if (id == -1) goto next;
        if (UnitActor_GetStatusIconPaletteSelector(e->b1d) == 0) {
            REG(0x40004ac) = x0 >> (4 - (p6 == 2));
        } else {
            REG(0x40004ac) = x1 >> (4 - (p6 == 2));
        }
        q = UiTexture_GetRect(t, id);
        w = q ? q->h4 : 0;
        hh = q ? q->h6 : 0;
        X = (q ? q->h0 : 0) << 12;
        Y = (q ? q->h2 : 0) << 12;
        A = w >> 1;
        B = hh >> 1;
        UnitActor_GetRenderPositionByUnit(e->f4, buf);
        REG(0x4000444) = 0;
        Trans(buf[0] - sx, buf[1] + e->b1e - sy - 0x20, -(0xa000 - buf[2] * 10));
        Scale(e->f18, e->f18, 0x1000);
        TC(X, Y);
        Vtx(-A, -B, 0);
        TC(X, Y + (hh << 12));
        Vtx(-A, B, 0);
        TC(X + (w << 12), Y + (hh << 12));
        Vtx(A, B, 0);
        TC(X + (w << 12), Y);
        Vtx(A, -B, 0);
        REG(0x4000448) = 1;
    }
next:
    i++;
cond:
    if (i < 12) goto body;
    REG(0x4000504) = 0;
}
