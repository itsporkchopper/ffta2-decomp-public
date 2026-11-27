#include "types.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off


typedef struct { u8 lo : 4; u8 hi : 4; } N;
typedef struct { s16 a, b, c, d; } Rect;
typedef struct { s16 v; u16 f : 1; } Cell;
typedef struct {
    u32 f0; u8 f4; u8 pad[7];
    u32 f0c, f10, f14, f18, f1c, f20, f24, f28, f2c, f30;
} OO;
typedef struct {
    s16 x, y;
    u16 f4, f6, f8;
    u8 fa, fb;
    u32 w;
    Cell c[4][2];
} S;
typedef struct { u8 w, h; u16 pad[4]; u16 cnt; } Hd;
typedef struct { u8 p[0x20]; } Pp;
typedef struct { Pp *p; } Gp;
typedef struct { u8 pad[8]; u8 d[2]; u8 pad2[2]; } C12;

extern u8 *gMapControl;
extern void *Map_ConfigureTileHighlightTexture(OO *, void *);
extern u8 *Map_GetTileByteGridCell(void *, u32, u32);
extern void Map_ApplyTileHighlightPalette(void *, void *, OO *, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern u8 Map_GetTileHeight(s32, s32);
extern void Map_TileToWorldPosition(s16 *, s16 *, s16 *, s32, s32, s32);
extern C12 *Map_GetCell(void *, u32, u32);
extern s32 Map_InitTileHighlightGeometry(S *, C12 *, s32);
extern BOOL Map_IntersectsViewportRectangle(void *, void *);
extern void Map_EmitMergedTileQuads(s32, S *, s32);

void Map_DrawVisibleTileGeometry(Hd *a0, void *b0)
{
    OO o;
    S s;
    Hd *l_a;
    void *l_b;
    u32 l_count;
    s32 l_ret;
    void *l_r;
    s16 av_;
    s16 bb_;
    s16 c_;
    Rect rc_;
    s32 ret;
    u8 x;
    u8 *np;
    C12 *cp;
    u8 y, row, col;

    l_a = a0;
    l_b = b0;
    l_count = 0;
    l_r = Map_ConfigureTileHighlightTexture(&o, l_a);
    if (l_r == 0) return;
    *(vu32 *)0x40004a8 = (o.f28 >> 3) | (o.f0c << 26) | (o.f10 << 30) | (o.f14 << 20)
        | (o.f18 << 23) | (o.f1c << 16) | (o.f20 << 18) | (o.f24 << 29);
    *(vu32 *)0x40004a4 = (o.f4 << 16) | ((o.f0 << 4) | 0xc0);
    *(vu32 *)0x4000480 = 0x7fff;
    y = 0;
    goto ycond;
ybody:
    x = 0;
    goto xcond;
xbody:
    np = Map_GetTileByteGridCell(l_a, x, y);
    if (np == 0) goto xnext;
    if (((N *)np)->lo == 0) goto xnext;
    Map_ApplyTileHighlightPalette(l_a, l_r, &o, ((N *)np)->lo);
    MI_CpuFill8(&s, 0, 0x30);
    s.f8 = 0x7fff;
    s.fa = 0x1f;
    ret = Map_GetTileHeight(x, y);
    Map_TileToWorldPosition(&av_, &bb_, &c_, x, ret, y);
    cp = Map_GetCell(l_b, x, y);
    l_ret = Map_InitTileHighlightGeometry(&s, cp, ((N *)np)->lo);
    row = 0;
    goto rowcond;
rowbody:
    col = 0;
    goto colcond;
colbody:
    av_ = (((N *)&cp->d[row])->lo & (1 << col)) ? (s16)(((x + 1) << 5) + 0x10) : (s16)((x << 5) + 0x10);
    s.c[col][row].v = av_ + c_;
    if (((N *)&cp->d[row])->hi & (1 << col)) {
        s.c[col][row].f = 1;
    }
    col++;
colcond:
    if (col < s.fb) goto colbody;
    row++;
rowcond:
    if (row < 2) goto rowbody;
    av_ = (x << 5) + 0x10;
    s.x = (av_ - c_) >> 1;
    s.y = ((av_ + c_) >> 2) - (bb_ >> 1);
    s.x += 0x200;
    s.y += 0x100;
    s.x -= 0x10;
    s.y -= 8;
    rc_.a = s.x;
    rc_.b = s.y;
    rc_.c = s.x + 0x20;
    rc_.d = s.y + s.fb * 8;
    if (Map_IntersectsViewportRectangle(gMapControl + 0x20, &rc_) == 0) goto xnext;
    Map_EmitMergedTileQuads(l_ret, &s, 0);
    l_count = (u16)(l_count + 1);
    if (l_count == l_a->cnt) return;
xnext:
    x++;
xcond:
    if (x < l_a->w) goto xbody;
    y++;
ycond:
    if (y < l_a->h) goto ybody;
}
