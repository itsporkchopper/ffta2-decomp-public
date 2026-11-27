#include "types.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
typedef struct { u16 x, y, w, h; } Rect;
typedef struct { u8 pad0[6]; u8 b6; u8 pad1[9]; u8 b10; u8 b11; u16 h12; u8 pad2[0x24]; s32 f38; } Tab;
typedef struct {
    u8 a0, a1, a2, a3, a4, a5, a6, a7;
    s32 w8, wc, w10, w14, w18, w1c, w20, w24;
} Ent;
typedef struct {
    s32 h;
    s16 w4, w6;
    s32 w8, wc;
    s32 w10, w14;
    s16 h18, h1a, h1c, h1e;
    u8 b20;
    u8 pad21[3];
    s32 w24, w28, w2c, w30, w34, w38, w3c, w40, w44, w48, w4c, w50, w54;
    u8 b58;
    u8 pad59[3];
} Sub;
typedef struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1; u32 b8 : 1; u32 b9 : 1; u32 b10 : 1; u32 b11 : 1; u32 b12 : 1; u32 b13 : 1; u32 rest : 18; } Bits;
typedef struct {
    u8 pad0[8];
    u32 id;
    s32 kind;
    s16 x10;
    s16 x12;
    u16 w14;
    u8 b16;
    u8 pad17;
    Ent e[9];
    u8 pad180[0x180 - 0x180];
    s32 f180, f184, f188, f18c, f190;
    s16 x194pad;
    u8 pad196[0x1a0 - 0x196];
    s32 f1a0;
    s32 f1a4;
    s32 f1a8;
    u8 pad1ac[0x1b0 - 0x1ac];
    Sub s1;
    Sub s2;
    u8 pad268[0x270 - 0x268];
    Bits fl270;
    u8 pad274[0x354 - 0x274];
    s16 x354[10];
    s16 x368[10];
    u8 pad37c[0x37c - 0x37c];
    s32 f37c, f380;
    u8 pad384[0x388 - 0x384];
    s32 f388;
    Bits fl38c;
} Obj;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s16 s10;
    s16 s12;
    u8 b14;
    u8 b15;
    u8 pad16[2];
    s32 f18;
    u8 pad1c[4];
    Bits f20;
} Par;
typedef struct { u8 pad[4]; struct { u8 pad[8]; s32 cnt; } *list; } G;

extern const u8 gObjStandardFramedWindowTextureNameStorage[], gObjFullWidthFramedWindowTextureNameStorage[];
extern G gObjManager;
extern void *Mem_AllocSigned(s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void Obj_InitBaseState(Obj *);
extern void Obj_SetUpdateEnabled(Obj *, s32);
extern void Obj_SetDrawEnabled(Obj *, s32);
extern Tab *UiTexture_FindWindowTitle(s32);
extern Rect *UiTexture_GetWindowTitleRect(s32);
extern s32 Obj_GetWindowPaletteIndex(void);
extern s32 UiTexture_GetPaletteAddress(Tab *, s32);
extern void *UiTexture_FindByName(const u8 *);
extern Rect *UiTexture_GetRect(void *, s32);
extern void DList_Append(Obj *, void *);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
Obj *Obj_CreateFramedWindow(Par *parameters, u32 contentWidthPixels, s32 contentLineCount)
{
    Obj *window;
    s32 sourceTextureXFx12;
    Sub *titleDrawState;
    Tab *titleTexture;
    s32 titleHeightPixels;
    s32 sourceTextureYFx12, titleHeightFx12, q, framePaletteStrideBytes;
    Rect *titleTextureRect;
    s32 i, frameColumn, framePieceIndex;
    Tab *frameTexture;
    Rect *frameTextureRects[9];
    window = (Obj *)Mem_AllocSigned(3, 0x390);
    MI_CpuFill8(window, 0, 0x390);
    window->f37c = parameters->f0;
    window->f380 = parameters->f8;
    window->f388 = parameters->fc;
    Obj_InitBaseState(window);
    window->fl270.b13 = parameters->f20.b12;
    window->s1.h = parameters->f18;
    if (window->s1.h != 0) {
        s32 titlePaletteStrideBytes;
        s32 titleWidthFx12;
        titleDrawState = &window->s1;
        titleTexture = UiTexture_FindWindowTitle(window->s1.h);
        titleTextureRect = UiTexture_GetWindowTitleRect(window->s1.h);
        sourceTextureXFx12 = (titleTextureRect ? titleTextureRect->x : 0) << 12;
        sourceTextureYFx12 = (titleTextureRect ? titleTextureRect->y : 0) << 12;
        titleWidthFx12 = (titleTextureRect ? titleTextureRect->w : 0) << 12;
        titleHeightPixels = titleTextureRect ? titleTextureRect->h : 0;
        titleHeightFx12 = titleHeightPixels << 12;
        titleDrawState->w24 = titleTexture->b6;
        titleDrawState->w28 = titleTexture->b10;
        titleDrawState->w2c = titleTexture->b11;
        titleDrawState->w30 = titleTexture->f38;
        q = Obj_GetWindowPaletteIndex();
        titlePaletteStrideBytes = titleTexture->h12;
        titleDrawState->w34 = q * titlePaletteStrideBytes + UiTexture_GetPaletteAddress(titleTexture, 0);
        titleDrawState->w38 = sourceTextureXFx12;
        titleDrawState->w48 = sourceTextureYFx12;
        titleDrawState->w3c = sourceTextureXFx12;
        titleDrawState->w4c = sourceTextureYFx12 + (titleHeightPixels << 12);
        titleDrawState->w40 = sourceTextureXFx12 + titleWidthFx12;
        titleDrawState->w50 = sourceTextureYFx12 + (titleHeightPixels << 12);
        titleDrawState->w44 = sourceTextureXFx12 + titleWidthFx12;
        titleDrawState->w54 = sourceTextureYFx12;
        titleDrawState->w4 = 6;
        titleDrawState->w6 = 2;
        titleDrawState->w8 = 100;
        titleDrawState->w10 = titleWidthFx12;
        titleDrawState->w14 = titleHeightFx12;
        titleDrawState->h18 = 0x7fff;
        titleDrawState->h1a = 0x7fff;
        titleDrawState->h1c = 0x7fff;
        titleDrawState->h1e = 0x7fff;
        titleDrawState->b20 = 0x1f;
    }
    window->id = gObjManager.list->cnt;
    window->kind = 1;
    switch (window->f37c) {
    case 0:
        window->w14 = parameters->b14;
        window->b16 = parameters->b15;
        break;
    case 1:
        q = parameters->b14;
        if (q <= contentWidthPixels) q = contentWidthPixels;
        window->w14 = q + 0x10;
        if (window->s1.h == 0) window->b16 = (contentLineCount << 4) + 8;
        else window->b16 = (contentLineCount << 4) + 0x11;
        break;
    case 2:
        q = parameters->b14;
        if (q <= contentWidthPixels) q = contentWidthPixels;
        window->w14 = q + 0x10;
        window->b16 = parameters->b15;
        break;
    case 3:
        window->w14 = parameters->b14;
        if (window->s1.h == 0) window->b16 = (contentLineCount << 4) + 8;
        else window->b16 = (contentLineCount << 4) + 0x11;
        break;
    }
    q = parameters->s10;
    if (q != 0x7fff) window->x10 = q;
    else window->x10 = (0x100 - window->w14) >> 1;
    q = parameters->s12;
    if (q == 0x7fff) {
        window->x12 = (0xc0 - window->b16) >> 1;
    } else {
        switch (parameters->f4) {
        case 0:
        case 1:
            window->x12 = q;
            break;
        case 2:
        case 3:
            window->x12 = 0xc0 - window->b16 + q;
            break;
        }
    }
    if (window->f388 != 1) {
        if (window->f388 == 0) {
            frameTexture = UiTexture_FindByName(gObjStandardFramedWindowTextureNameStorage);
            frameTextureRects[0] = UiTexture_GetRect(frameTexture, 0);
            frameTextureRects[1] = UiTexture_GetRect(frameTexture, 1);
            frameTextureRects[2] = UiTexture_GetRect(frameTexture, 2);
            frameTextureRects[3] = UiTexture_GetRect(frameTexture, 3);
            frameTextureRects[4] = UiTexture_GetRect(frameTexture, 4);
            frameTextureRects[5] = UiTexture_GetRect(frameTexture, 5);
            frameTextureRects[6] = UiTexture_GetRect(frameTexture, 6);
            frameTextureRects[7] = UiTexture_GetRect(frameTexture, 7);
            frameTextureRects[8] = UiTexture_GetRect(frameTexture, 8);
        } else if (window->f388 == 2) {
            window->x10 = 0;
            window->w14 = 0x100;
            *(u32 *)&parameters->f20 |= 4;
            frameTexture = UiTexture_FindByName(gObjFullWidthFramedWindowTextureNameStorage);
            frameTextureRects[0] = UiTexture_GetRect(frameTexture, 0);
            frameTextureRects[1] = UiTexture_GetRect(frameTexture, 1);
            frameTextureRects[2] = UiTexture_GetRect(frameTexture, 2);
            frameTextureRects[3] = UiTexture_GetRect(frameTexture, 3);
            frameTextureRects[4] = UiTexture_GetRect(frameTexture, 4);
            frameTextureRects[5] = UiTexture_GetRect(frameTexture, 5);
            frameTextureRects[6] = UiTexture_GetRect(frameTexture, 6);
            frameTextureRects[7] = UiTexture_GetRect(frameTexture, 7);
            frameTextureRects[8] = UiTexture_GetRect(frameTexture, 8);
        }
        i = 0;
        goto c1;
b1:
        { s32 sizedPieceByteOffset = i * 0x28;
        Rect *sizeSourceRect;
        ((Ent *)((u8 *)window + sizedPieceByteOffset + 0x18))->a0 = 1;
        sizeSourceRect = frameTextureRects[i];
        ((Ent *)((u8 *)window + sizedPieceByteOffset + 0x18))->a3 = sizeSourceRect ? sizeSourceRect->w : 0;
        ((Ent *)((u8 *)window + sizedPieceByteOffset + 0x18))->a4 = sizeSourceRect ? sizeSourceRect->h : 0;
        }
        i++;
c1:
        if (i < 9) goto b1;
        i = 0;
        goto c2;
b2:
        if (i != 4) {
            window->e[i].a5 = window->e[i].a3;
            window->e[i].a6 = window->e[i].a4;
        }
        i += 2;
c2:
        if (i < 9) goto b2;
        {
            s16 interiorWidthPixels = window->w14 - window->e[0].a5 * 2;
            s16 interiorHeightPixels;
            s32 bottomLeftHeightPixels;
            if (interiorWidthPixels < 0) interiorWidthPixels = 0;
            bottomLeftHeightPixels = window->e[6].a6; interiorHeightPixels = window->b16 - (window->e[0].a6 + bottomLeftHeightPixels);
            if (interiorHeightPixels < 0) {
                window->e[0].a6 = window->b16 - bottomLeftHeightPixels;
                window->e[2].a6 = window->e[0].a6;
                interiorHeightPixels = 0;
            }
            window->e[4].a5 = (u8)interiorWidthPixels;
            window->e[4].a6 = (u8)interiorHeightPixels;
            window->e[1].a5 = (u8)interiorWidthPixels;
            window->e[1].a6 = window->e[0].a6;
            window->e[3].a5 = window->e[0].a5;
            window->e[3].a6 = (u8)interiorHeightPixels;
            window->e[5].a5 = window->e[2].a5;
            window->e[5].a6 = (u8)interiorHeightPixels;
            window->e[7].a5 = (u8)interiorWidthPixels;
            window->e[7].a6 = window->e[6].a6;
        }
        i = 0;
        goto ci;
bi:
        frameColumn = 0;
        goto cj;
bj:
        {
        s32 placedPieceByteOffset;
        framePieceIndex = frameColumn + i * 3;
        if (frameColumn == 0) {
            placedPieceByteOffset = framePieceIndex * 0x28;
            *((u8 *)window + placedPieceByteOffset + 0x19) = 0;
        } else {
            { u8 nextFramePieceX = window->e[frameColumn - 1 + i * 3].a1 + window->e[frameColumn - 1 + i * 3].a5;
            placedPieceByteOffset = framePieceIndex * 0x28;
            *((u8 *)window + placedPieceByteOffset + 0x19) = nextFramePieceX; }
        }
        if (i == 0) *((u8 *)window + placedPieceByteOffset + 0x1a) = 0;
        else *((u8 *)window + placedPieceByteOffset + 0x1a) = window->e[frameColumn + (i - 1) * 3].a2 + window->e[frameColumn + (i - 1) * 3].a6;
        }
        frameColumn++;
cj:
        if (frameColumn < 3) goto bj;
        i++;
ci:
        if (i < 3) goto bi;
        i = 0;
        goto c3;
b3:
        {
        s32 frameSourceWidthPixels, frameSourceHeightPixels; Rect *coordinateSourceRect;
        coordinateSourceRect = frameTextureRects[i];
        sourceTextureXFx12 = (coordinateSourceRect ? coordinateSourceRect->x : 0) << 12;
        sourceTextureYFx12 = (coordinateSourceRect ? coordinateSourceRect->y : 0) << 12;
        frameSourceWidthPixels = window->e[i].a3;
        frameSourceHeightPixels = window->e[i].a4;
        window->e[i].w8 = sourceTextureXFx12;
        window->e[i].w18 = sourceTextureYFx12;
        window->e[i].wc = sourceTextureXFx12;
        window->e[i].w1c = sourceTextureYFx12 + (frameSourceHeightPixels << 12);
        window->e[i].w10 = sourceTextureXFx12 + (frameSourceWidthPixels << 12);
        window->e[i].w20 = sourceTextureYFx12 + (frameSourceHeightPixels << 12);
        window->e[i].w14 = sourceTextureXFx12 + (frameSourceWidthPixels << 12);
        window->e[i].w24 = sourceTextureYFx12;
        }
        i++;
c3:
        if (i < 9) goto b3;
        window->f180 = frameTexture->b6;
        window->f184 = frameTexture->b10;
        window->f188 = frameTexture->b11;
        window->f18c = frameTexture->f38;
        q = Obj_GetWindowPaletteIndex();
        framePaletteStrideBytes = frameTexture->h12;
        window->f190 = q * framePaletteStrideBytes + UiTexture_GetPaletteAddress(frameTexture, 0);
    }
    Obj_SetUpdateEnabled(window, 0);
    Obj_SetDrawEnabled(window, 0);
    window->x194pad = 0;
    window->f1a0 = 0;
    if (window->f380 == 1) window->f1a8 = 0;
    else window->f1a8 = 0x1000;
    window->fl270.b11 = parameters->f20.b10;
    window->fl270.b5 = parameters->f20.b0;
    window->fl270.b6 = parameters->f20.b1;
    window->fl270.b7 = parameters->f20.b2;
    window->fl270.b8 = parameters->f20.b6;
    window->fl270.b9 = parameters->f20.b7;
    window->fl270.b12 = parameters->f20.b11;
    window->fl38c.b0 = parameters->f20.b5;
    window->fl38c.b1 = parameters->f20.b9;
    i = 0;
    goto clast;
blast:
    window->x354[i] = -1;
    window->x368[i] = -1;
    i++;
clast:
    if (i < 10) goto blast;
    DList_Append(window, gObjManager.list);
    gObjManager.list->cnt++;
    return window;
}
