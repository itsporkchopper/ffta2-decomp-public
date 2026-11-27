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
s32 Obj_CreateListWindow(A *config, u8 *listData)
{
    s32 i;
    s32 j;
    s32 frameColumn;
    s32 textureTopFixed;
    O *o;
    Q *frameTextureRects[9];
    Q *threePieceOverlayRects[3];
    Q *twoPieceOverlayRects[2];
    R *frameTexture;
    o = UiTexture_FindByName(gObjListWindowThreePieceOverlayLoadTextureNameStorage);
    i = (s32)UiTexture_FindByName(gObjListWindowTwoPieceOverlayLoadTextureNameStorage);
    threePieceOverlayRects[0] = UiTexture_GetRect(o, 0);
    threePieceOverlayRects[1] = UiTexture_GetRect(o, 1);
    threePieceOverlayRects[2] = UiTexture_GetRect(o, 2);
    twoPieceOverlayRects[0] = UiTexture_GetRect((void *)i, 6);
    twoPieceOverlayRects[1] = UiTexture_GetRect((void *)i, 7);
    o = Mem_AllocSigned(3, 0x908);
    MI_CpuFill8(o, 0, 0x908);
    o->h674 = -1;
    o->f820 = (s32)Pad_GetHeld;
    o->f824 = (s32)Pad_GetPressed;
    o->f828 = (s32)Pad_GetRepeat;
    o->h82c = 1;
    o->h82e = 2;
    { s32 frameTextureMode = config->f10;
    o->f684 = frameTextureMode;
    frameTexture = Obj_GetListFrameTextureRects(frameTextureRects, frameTextureMode); }
    o->b907 = config->f48b4 & 1;
    o->f67c = config->f0;
    o->f678 = config->f4;
    o->f680 = config->f8;
    {
        u8 configuredVisibleRows = config->b1a;
        o->b68d = configuredVisibleRows;
        o->f81c = (s32)Mem_AllocSigned(3, (configuredVisibleRows + 2) << 3);
    }
    i = 0;
    goto cx;
bx:
    ((s32 *)o->f81c)[i] = -1;
    i++;
cx:
    if (i < (o->b68d + 2) * 2) goto bx;
    {
        u32 choiceCount = *listData;
        if (config->b1b >= choiceCount) config->b1b = choiceCount - 1;
    }
    o->b68e = config->b1b;
    if (config->b1c > 0 && config->b1c < config->b1a) {
        o->b68f = config->b1c;
    } else {
        u32 visibleRowCount = o->b68d;
        u32 selectedChoiceIndex = o->b68e;
        if (selectedChoiceIndex < visibleRowCount) {
            o->b68f = selectedChoiceIndex;
        } else {
            s32 choicesFromSelection = *listData - selectedChoiceIndex;
            if (choicesFromSelection < (s32)visibleRowCount) o->b68f = visibleRowCount - choicesFromSelection;
            else o->b68f = 0;
        }
    }
    o->f690 = 0;
    o->f1a4 = 0;
    o->fl.b4 = 0;
    if (config->f40) o->f824 = config->f40;
    if (config->f44) o->f828 = config->f44;
    if (config->f3c) o->f820 = config->f3c;
    Obj_InitBaseState(o);
    {
        s32 titleMinimumWidth = Obj_ConfigureListWindowTitleGraphics(o, config);
        o->f8 = gObjManager.list->id;
        o->fc = 2;
        Obj_CalculateListWindowWidth(o, config, listData, titleMinimumWidth);
    }
    Obj_ConfigureListWindowHeightAndPlacement(o, config);
    LB(1, i) {
        o->e[i].b0 = 1;
        o->e[i].b3 = QW(frameTextureRects[i]);
        o->e[i].b4 = QH(frameTextureRects[i]);
    } LE(1, i, i++, i < 9)
    LB(2, i) {
        if (i != 4) {
            o->e[i].b5 = o->e[i].b3;
            o->e[i].b6 = o->e[i].b4;
        }
    } LE(2, i, i += 2, i < 9)
    {
        s32 frameInnerWidth, frameInnerHeight;
        frameInnerWidth = (s16)(o->w14 - o->e[0].b5 * 2);
        if (frameInnerWidth < 0) frameInnerWidth = 0;
        frameInnerHeight = (s16)(o->b16 - (o->e[0].b6 + o->e[6].b6));
        if (frameInnerHeight < 0) {
            o->e[0].b6 = o->b16 - o->e[6].b6;
            o->e[2].b6 = o->e[0].b6;
            frameInnerHeight = 0;
        }
        o->e[4].b5 = frameInnerWidth;
        o->e[4].b6 = frameInnerHeight;
        o->e[1].b5 = frameInnerWidth;
        o->e[1].b6 = o->e[0].b6;
        o->e[3].b5 = o->e[0].b5;
        o->e[3].b6 = frameInnerHeight;
        o->e[5].b5 = o->e[2].b5;
        o->e[5].b6 = frameInnerHeight;
        o->e[7].b5 = frameInnerWidth;
        o->e[7].b6 = o->e[6].b6;
    }
    if (o->f67c == 1) {
        LB(3, i) {
            o->e[i + 3].b6 -= (threePieceOverlayRects[i] == 0 ? 0 : threePieceOverlayRects[i]->h);
        } LE(3, i, i++, i < 3)
        LB(4, i) {
            o->f[i].b3 = QW(threePieceOverlayRects[i]);
            o->f[i].b4 = QH(threePieceOverlayRects[i]);
            o->f[i].b5 = o->e[i].b5;
            o->f[i].b6 = o->f[i].b4;
        } LE(4, i, i++, i < 3)
    }
    if (o->f67c == 2) {
        LB(5, i) {
            o->g[i].b3 = QW(twoPieceOverlayRects[i]);
            o->g[i].b6 = o->g[i].b4 = QH(twoPieceOverlayRects[i]);
        } LE(5, i, i++, i < 2)
        o->g[0].b5 = o->g[0].b3;
        o->g[1].b5 = o->w14 - o->g[0].b3;
    }
    LB(6, j) {
        frameColumn = 0;
        goto cj;
bj:
        if (frameColumn == 0) o->e[frameColumn + j * 3].b1 = 0;
        else o->e[frameColumn + j * 3].b1 = o->e[frameColumn - 1 + j * 3].b1 + o->e[frameColumn - 1 + j * 3].b5;
        if (j == 0) o->e[frameColumn + j * 3].b2 = 0;
        else o->e[frameColumn + j * 3].b2 = o->e[frameColumn + (j - 1) * 3].b2 + o->e[frameColumn + (j - 1) * 3].b6;
        frameColumn++;
cj:
        if (frameColumn < 3) goto bj;
    } LE(6, j, j++, j < 3)
    if (o->f67c == 1) {
        LB(7, i) {
            o->e[i + 3].b2 += (threePieceOverlayRects[i] == 0 ? 0 : threePieceOverlayRects[i]->h);
            o->e[i + 6].b2 += (threePieceOverlayRects[i] == 0 ? 0 : threePieceOverlayRects[i]->h);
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
        s32 frameTextureLeftFixed;
        Q *frameTextureRect = frameTextureRects[i];
        s32 frameTextureWidth, frameTextureHeight;
        frameTextureLeftFixed = QX(frameTextureRect) << 12;
        textureTopFixed = QY(frameTextureRect) << 12;
        frameTextureWidth = o->e[i].b3;
        frameTextureHeight = o->e[i].b4;
        o->e[i].w8 = frameTextureLeftFixed;
        o->e[i].w18 = textureTopFixed;
        o->e[i].wc = frameTextureLeftFixed;
        o->e[i].w1c = textureTopFixed + (frameTextureHeight << 12);
        o->e[i].w10 = frameTextureLeftFixed + (frameTextureWidth << 12);
        o->e[i].w20 = textureTopFixed + (frameTextureHeight << 12);
        o->e[i].w14 = frameTextureLeftFixed + (frameTextureWidth << 12);
        o->e[i].w24 = textureTopFixed;
    } LE(9, i, i++, i < 9)
    LB(10, i) {
        s32 threePieceTextureLeftFixed;
        Q *threePieceTextureRect = threePieceOverlayRects[i];
        s32 threePieceTextureWidth, threePieceTextureHeight;
        threePieceTextureLeftFixed = QX(threePieceTextureRect) << 12;
        textureTopFixed = QY(threePieceTextureRect) << 12;
        threePieceTextureWidth = o->f[i].b3;
        threePieceTextureHeight = o->f[i].b4;
        o->f[i].w8 = threePieceTextureLeftFixed;
        o->f[i].w18 = textureTopFixed;
        o->f[i].wc = threePieceTextureLeftFixed;
        o->f[i].w1c = textureTopFixed + (threePieceTextureHeight << 12);
        o->f[i].w10 = threePieceTextureLeftFixed + (threePieceTextureWidth << 12);
        o->f[i].w20 = textureTopFixed + (threePieceTextureHeight << 12);
        o->f[i].w14 = threePieceTextureLeftFixed + (threePieceTextureWidth << 12);
        o->f[i].w24 = textureTopFixed;
    } LE(10, i, i++, i < 3)
    LB(11, i) {
        s32 twoPieceTextureLeftFixed;
        Q *twoPieceTextureRect = twoPieceOverlayRects[i];
        s32 twoPieceTextureWidth, twoPieceTextureHeight;
        twoPieceTextureLeftFixed = QX(twoPieceTextureRect) << 12;
        textureTopFixed = QY(twoPieceTextureRect) << 12;
        twoPieceTextureWidth = o->g[i].b3;
        twoPieceTextureHeight = o->g[i].b4;
        o->g[i].w8 = twoPieceTextureLeftFixed;
        o->g[i].w18 = textureTopFixed;
        o->g[i].wc = twoPieceTextureLeftFixed;
        o->g[i].w1c = textureTopFixed + (twoPieceTextureHeight << 12);
        o->g[i].w10 = twoPieceTextureLeftFixed + (twoPieceTextureWidth << 12);
        o->g[i].w20 = textureTopFixed + (twoPieceTextureHeight << 12);
        o->g[i].w14 = twoPieceTextureLeftFixed + (twoPieceTextureWidth << 12);
        o->g[i].w24 = textureTopFixed;
    } LE(11, i, i++, i < 2)
    if (config->f10 == 0 && config->f8 == 2) {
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
    o->f180 = frameTexture->b6;
    o->f184 = frameTexture->b10;
    o->f188 = frameTexture->b11;
    o->f18c = frameTexture->f38;
    {
        s32 paletteIndex = Obj_GetWindowPaletteIndex();
        s32 paletteBankStride = frameTexture->h12;
        o->f190 = paletteIndex * paletteBankStride + UiTexture_GetPaletteAddress(frameTexture, 0);
    }
    Obj_SetUpdateEnabled(o, 0);
    Obj_SetDrawEnabled(o, 0);
    o->h194 = 5;
    o->f1a0 = 0;
    if (o->f680 == 3) o->f1a8 = 0;
    else o->f1a8 = 0x1000;
    o->fl.b9 = config->f48b2;
    o->fl.b10 = config->f48b3;
    o->fl.b5 = config->f48b0;
    o->fl.b6 = config->f48b1;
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
    Obj_BuildListTextRows(o, listData, config->f2c);
    if (o->f67c == 2 && config->f34 != 0) {
        W extraTextParameters;
        MI_CpuFill8(&extraTextParameters, 0, 0x160);
        extraTextParameters.g = 1;
        extraTextParameters.f150 = 0x1f;
        extraTextParameters.f152 = 0x7fff;
        extraTextParameters.e = config->f34;
        extraTextParameters.g = 1;
        extraTextParameters.a = o->x10 + 0xf;
        extraTextParameters.b = o->x12 + 1;
        o->h674 = TextObject_CreateWithGlyphUpload(&extraTextParameters);
    }
    Obj_SetListWindowTextVisible(o, 0);
    return o->f8;
}
