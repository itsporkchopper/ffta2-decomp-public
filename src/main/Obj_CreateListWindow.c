#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
typedef struct { u16 x, y, w, h; } Q;
typedef struct { u8 b0, b1, b2, b3, b4, b5, b6, b7; s32 w8, wc, w10, w14, w18, w1c, w20, w24; } E;
typedef struct {
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1;
    u32 b8 : 1; u32 b9 : 1; u32 b10 : 1;
} Fl;
typedef struct {
    u8 pad0[8];
    s32 f8, fc;
    s16 x10, x12;
    u16 w14;
    u8 b16;
    u8 pad17;
    E e[9];
    s32 f180, f184, f188, f18c, f190;
    u16 h194;
    u8 pad196[0x1a0 - 0x196];
    s32 f1a0, f1a4, f1a8;
    u8 pad1ac[4];
    s32 f1b0;
    u8 pad1b4[0x270 - 0x1b4];
    Fl fl;
    s32 a[128];
    s32 b[128];
    s16 h674;
    u8 pad676[2];
    s32 f678, f67c, f680, f684;
    u8 pad688[5];
    u8 b68d, b68e, b68f;
    s32 f690;
    u8 pad694[4];
    u8 b698, b699;
    u8 pad69a[0x81c - 0x69a];
    s32 f81c, f820, f824, f828;
    u16 h82c, h82e;
    u8 pad830[4];
    E f[3];
    E g[2];
    u8 pad8fc[0x907 - 0x8fc];
    u8 b907;
} O;
typedef struct {
    u8 p0[6]; u8 b6; u8 p7[9]; u8 b10; u8 b11; u16 h12; u8 p14[0x24]; s32 f38;
} R;
typedef struct { u8 p0[8]; u32 id; } L;
typedef struct { u32 f0; L *list; } G;
typedef struct { s32 a, b; } P2;
typedef struct {
    s32 f0, f4, f8, fc, f10;
    u8 p14[6];
    u8 b1a, b1b;
    s8 b1c;
    u8 p1d[0x2c - 0x1d];
    P2 f2c; s32 f34;
    u8 p38[4];
    s32 f3c, f40, f44;
    u32 f48b0 : 1; u32 f48b1 : 1; u32 f48b2 : 1; u32 f48b3 : 1; u32 f48b4 : 1;
} A;
typedef struct {
    s16 a; s16 b; u32 c; u32 d; u32 e; u8 pad[0x140]; u8 f150; u8 p1; s16 f152; u8 p2[8]; u8 g : 1; u8 h : 1; u8 p3[3];
} W;
extern G gObjManager;
extern const u8 gObjListWindowThreePieceOverlayLoadTextureNameStorage[], gObjListWindowTwoPieceOverlayLoadTextureNameStorage[];
extern void *UiTexture_FindByName(const u8 *p);
extern void *UiTexture_GetRect(void *t, s32 i);
extern void *Mem_AllocSigned(s32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Pad_GetHeld(void);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern R *Obj_GetListFrameTextureRects(Q **o, s32 mode);
extern void Obj_InitBaseState(O *o);
extern s32 Obj_ConfigureListWindowTitleGraphics(O *o, A *a);
extern void Obj_CalculateListWindowWidth(O *o, A *a, u8 *b, s32 c);
extern void Obj_ConfigureListWindowHeightAndPlacement(O *o, A *a);
extern void Obj_FlipListFramePieceHorizontal(O *o, s32 i);
extern void Obj_FlipListFramePieceVertical(O *o, s32 i);
extern s32 Obj_GetWindowPaletteIndex(void);
extern s32 UiTexture_GetPaletteAddress(R *r, s32 v);
extern void Obj_SetUpdateEnabled(O *o, s32 v);
extern void Obj_SetDrawEnabled(O *o, s32 v);
extern void DList_Append(O *o, L *l);
extern void Obj_BuildListTextRows(O *o, u8 *b, P2 c);
extern s32 TextObject_CreateWithGlyphUpload(W *w);
extern void Obj_SetListWindowTextVisible(O *o, s32 v);
#define LB(n, v) v = 0; goto c##n; b##n:
#define LE(n, v, st, cond) st; c##n: if (cond) goto b##n;
#define QW(q) ((q) ? (q)->w : 0)
#define QH(q) ((q) ? (q)->h : 0)
#define QX(q) ((q) ? (q)->x : 0)
#define QY(q) ((q) ? (q)->y : 0)
s32 Obj_CreateListWindow(A *a, u8 *b)
{
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    O *o;
    Q *p20[9];
    Q *p14[3];
    Q *pc[2];
    R *r;
    o = UiTexture_FindByName(gObjListWindowThreePieceOverlayLoadTextureNameStorage);
    i = (s32)UiTexture_FindByName(gObjListWindowTwoPieceOverlayLoadTextureNameStorage);
    p14[0] = UiTexture_GetRect(o, 0);
    p14[1] = UiTexture_GetRect(o, 1);
    p14[2] = UiTexture_GetRect(o, 2);
    pc[0] = UiTexture_GetRect((void *)i, 6);
    pc[1] = UiTexture_GetRect((void *)i, 7);
    o = Mem_AllocSigned(3, 0x908);
    MI_CpuFill8(o, 0, 0x908);
    o->h674 = -1;
    o->f820 = (s32)Pad_GetHeld;
    o->f824 = (s32)Pad_GetPressed;
    o->f828 = (s32)Pad_GetRepeat;
    o->h82c = 1;
    o->h82e = 2;
    { s32 mode = a->f10;
    o->f684 = mode;
    r = Obj_GetListFrameTextureRects(p20, mode); }
    o->b907 = a->f48b4 & 1;
    o->f67c = a->f0;
    o->f678 = a->f4;
    o->f680 = a->f8;
    {
        u8 t = a->b1a;
        o->b68d = t;
        o->f81c = (s32)Mem_AllocSigned(3, (t + 2) << 3);
    }
    i = 0;
    goto cx;
bx:
    ((s32 *)o->f81c)[i] = -1;
    i++;
cx:
    if (i < (o->b68d + 2) * 2) goto bx;
    {
        u32 t = *b;
        if (a->b1b >= t) a->b1b = t - 1;
    }
    o->b68e = a->b1b;
    if (a->b1c > 0 && a->b1c < a->b1a) {
        o->b68f = a->b1c;
    } else {
        u32 w = o->b68d;
        u32 x = o->b68e;
        if (x < w) {
            o->b68f = x;
        } else {
            s32 d = *b - x;
            if (d < (s32)w) o->b68f = w - d;
            else o->b68f = 0;
        }
    }
    o->f690 = 0;
    o->f1a4 = 0;
    o->fl.b4 = 0;
    if (a->f40) o->f824 = a->f40;
    if (a->f44) o->f828 = a->f44;
    if (a->f3c) o->f820 = a->f3c;
    Obj_InitBaseState(o);
    {
        s32 c = Obj_ConfigureListWindowTitleGraphics(o, a);
        o->f8 = gObjManager.list->id;
        o->fc = 2;
        Obj_CalculateListWindowWidth(o, a, b, c);
    }
    Obj_ConfigureListWindowHeightAndPlacement(o, a);
    LB(1, i) {
        o->e[i].b0 = 1;
        o->e[i].b3 = QW(p20[i]);
        o->e[i].b4 = QH(p20[i]);
    } LE(1, i, i++, i < 9)
    LB(2, i) {
        if (i != 4) {
            o->e[i].b5 = o->e[i].b3;
            o->e[i].b6 = o->e[i].b4;
        }
    } LE(2, i, i += 2, i < 9)
    {
        s32 t3, d;
        t3 = (s16)(o->w14 - o->e[0].b5 * 2);
        if (t3 < 0) t3 = 0;
        d = (s16)(o->b16 - (o->e[0].b6 + o->e[6].b6));
        if (d < 0) {
            o->e[0].b6 = o->b16 - o->e[6].b6;
            o->e[2].b6 = o->e[0].b6;
            d = 0;
        }
        o->e[4].b5 = t3;
        o->e[4].b6 = d;
        o->e[1].b5 = t3;
        o->e[1].b6 = o->e[0].b6;
        o->e[3].b5 = o->e[0].b5;
        o->e[3].b6 = d;
        o->e[5].b5 = o->e[2].b5;
        o->e[5].b6 = d;
        o->e[7].b5 = t3;
        o->e[7].b6 = o->e[6].b6;
    }
    if (o->f67c == 1) {
        LB(3, i) {
            o->e[i + 3].b6 -= (p14[i] == 0 ? 0 : p14[i]->h);
        } LE(3, i, i++, i < 3)
        LB(4, i) {
            o->f[i].b3 = QW(p14[i]);
            o->f[i].b4 = QH(p14[i]);
            o->f[i].b5 = o->e[i].b5;
            o->f[i].b6 = o->f[i].b4;
        } LE(4, i, i++, i < 3)
    }
    if (o->f67c == 2) {
        LB(5, i) {
            o->g[i].b3 = QW(pc[i]);
            o->g[i].b6 = o->g[i].b4 = QH(pc[i]);
        } LE(5, i, i++, i < 2)
        o->g[0].b5 = o->g[0].b3;
        o->g[1].b5 = o->w14 - o->g[0].b3;
    }
    LB(6, j) {
        x = 0;
        goto cj;
bj:
        if (x == 0) o->e[x + j * 3].b1 = 0;
        else o->e[x + j * 3].b1 = o->e[x - 1 + j * 3].b1 + o->e[x - 1 + j * 3].b5;
        if (j == 0) o->e[x + j * 3].b2 = 0;
        else o->e[x + j * 3].b2 = o->e[x + (j - 1) * 3].b2 + o->e[x + (j - 1) * 3].b6;
        x++;
cj:
        if (x < 3) goto bj;
    } LE(6, j, j++, j < 3)
    if (o->f67c == 1) {
        LB(7, i) {
            o->e[i + 3].b2 += (p14[i] == 0 ? 0 : p14[i]->h);
            o->e[i + 6].b2 += (p14[i] == 0 ? 0 : p14[i]->h);
        } LE(7, i, i++, i < 3)
        LB(8, i) {
            if (i == 0) o->f[0].b1 = 0;
            else o->f[i].b1 = o->f[i - 1].b1 + o->f[i - 1].b5;
            o->f[i].b2 = o->e[0].b2 + o->e[0].b6;
        } LE(8, i, i++, i < 3)
    }
    if (o->f67c == 2) {
        o->g[0].b1 = 0;
        o->g[1].b1 = o->g[0].b5;
        o->g[0].b2 = 1;
        o->g[1].b2 = 1;
    }
    LB(9, i) {
        s32 x;
        Q *q = p20[i];
        s32 w, h;
        x = QX(q) << 12;
        y = QY(q) << 12;
        w = o->e[i].b3;
        h = o->e[i].b4;
        o->e[i].w8 = x;
        o->e[i].w18 = y;
        o->e[i].wc = x;
        o->e[i].w1c = y + (h << 12);
        o->e[i].w10 = x + (w << 12);
        o->e[i].w20 = y + (h << 12);
        o->e[i].w14 = x + (w << 12);
        o->e[i].w24 = y;
    } LE(9, i, i++, i < 9)
    LB(10, i) {
        s32 x;
        Q *q = p14[i];
        s32 w, h;
        x = QX(q) << 12;
        y = QY(q) << 12;
        w = o->f[i].b3;
        h = o->f[i].b4;
        o->f[i].w8 = x;
        o->f[i].w18 = y;
        o->f[i].wc = x;
        o->f[i].w1c = y + (h << 12);
        o->f[i].w10 = x + (w << 12);
        o->f[i].w20 = y + (h << 12);
        o->f[i].w14 = x + (w << 12);
        o->f[i].w24 = y;
    } LE(10, i, i++, i < 3)
    LB(11, i) {
        s32 x;
        Q *q = pc[i];
        s32 w, h;
        x = QX(q) << 12;
        y = QY(q) << 12;
        w = o->g[i].b3;
        h = o->g[i].b4;
        o->g[i].w8 = x;
        o->g[i].w18 = y;
        o->g[i].wc = x;
        o->g[i].w1c = y + (h << 12);
        o->g[i].w10 = x + (w << 12);
        o->g[i].w20 = y + (h << 12);
        o->g[i].w14 = x + (w << 12);
        o->g[i].w24 = y;
    } LE(11, i, i++, i < 2)
    if (a->f10 == 0 && a->f8 == 2) {
        LB(12, j) { Obj_FlipListFramePieceHorizontal(o, j); } LE(12, j, j++, j < 9)
        LB(13, i) {
            s32 *w = (s32 *)((u8 *)o + i * 4);
            s32 t;
            t = w[8]; w[8] = w[0x1c]; w[0x1c] = t;
            t = w[0x26]; w[0x26] = w[0x3a]; w[0x3a] = t;
            t = w[0x44]; w[0x44] = w[0x58]; w[0x58] = t;
        } LE(13, i, i++, i < 4)
    }
    if (o->f684 == 2) {
        Obj_FlipListFramePieceHorizontal(o, 2);
        Obj_FlipListFramePieceHorizontal(o, 5);
        Obj_FlipListFramePieceHorizontal(o, 8);
        Obj_FlipListFramePieceVertical(o, 6);
        Obj_FlipListFramePieceVertical(o, 7);
        Obj_FlipListFramePieceVertical(o, 8);
    }
    o->f180 = r->b6;
    o->f184 = r->b10;
    o->f188 = r->b11;
    o->f18c = r->f38;
    {
        s32 k = Obj_GetWindowPaletteIndex();
        s32 w = r->h12;
        o->f190 = k * w + UiTexture_GetPaletteAddress(r, 0);
    }
    Obj_SetUpdateEnabled(o, 0);
    Obj_SetDrawEnabled(o, 0);
    o->h194 = 5;
    o->f1a0 = 0;
    if (o->f680 == 3) o->f1a8 = 0;
    else o->f1a8 = 0x1000;
    o->fl.b9 = a->f48b2;
    o->fl.b10 = a->f48b3;
    o->fl.b5 = a->f48b0;
    o->fl.b6 = a->f48b1;
    LB(14, i) {
        o->a[i] = 0;
        o->b[i] = 0;
    } LE(14, i, i++, i < 0x80)
    DList_Append(o, gObjManager.list);
    o->b698 = 0;
    if (o->f67c == 2) {
        o->b699 = o->b16 - 0x17;
    } else if (o->f1b0 == 0) {
        o->b699 = o->b16 - 8;
    } else if (o->f684 == 0) {
        o->b699 = o->b16 - 0x14;
    } else {
        o->b699 = o->b16 - 0x11;
    }
    gObjManager.list->id++;
    Obj_BuildListTextRows(o, b, a->f2c);
    if (o->f67c == 2 && a->f34 != 0) {
        W w;
        MI_CpuFill8(&w, 0, 0x160);
        w.g = 1;
        w.f150 = 0x1f;
        w.f152 = 0x7fff;
        w.e = a->f34;
        w.g = 1;
        w.a = o->x10 + 0xf;
        w.b = o->x12 + 1;
        o->h674 = TextObject_CreateWithGlyphUpload(&w);
    }
    Obj_SetListWindowTextVisible(o, 0);
    return o->f8;
}
