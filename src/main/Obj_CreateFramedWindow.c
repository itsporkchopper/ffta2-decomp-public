#include "types.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
typedef struct { u16 x, y, w, h; } Rect;
typedef struct { u8 pad0[6]; u8 b6; u8 pad1[9]; u8 b10; u8 b11; u16 paletteBankStrideBytes; u8 pad2[0x24]; s32 f38; } Tab;
typedef struct {
    u8 enabled, xOffsetPixels, yOffsetPixels, sourceWidthPixels, sourceHeightPixels, drawWidthPixels, drawHeightPixels, a7;
    s32 textureU0Fx12, textureU1Fx12, textureU2Fx12, textureU3Fx12, textureV0Fx12, textureV1Fx12, textureV2Fx12, textureV3Fx12;
} Ent;
typedef struct {
    s32 titleSelector;
    s16 xOffsetPixels, yOffsetPixels;
    s32 w8, wc;
    s32 widthFx12, heightFx12;
    s16 h18, h1a, h1c, h1e;
    u8 b20;
    u8 pad21[3];
    s32 textureFormat, textureWidthSizeCode, textureHeightSizeCode, textureAddress, paletteAddress, textureU0Fx12, textureU1Fx12, textureU2Fx12, textureU3Fx12, textureV0Fx12, textureV1Fx12, textureV2Fx12, textureV3Fx12;
    u8 b58;
    u8 pad59[3];
} Sub;
typedef struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1; u32 b8 : 1; u32 b9 : 1; u32 b10 : 1; u32 b11 : 1; u32 b12 : 1; u32 b13 : 1; u32 rest : 18; } Bits;
typedef struct {
    u8 pad0[8];
    u32 id;
    s32 kind;
    s16 xPosition;
    s16 yPosition;
    u16 widthPixels;
    u8 heightPixels;
    u8 pad17;
    Ent framePieces[9];
    u8 pad180[0x180 - 0x180];
    s32 frameTextureFormat, frameTextureWidthSizeCode, frameTextureHeightSizeCode, frameTextureAddress, framePaletteAddress;
    s16 transitionCountdown;
    u8 pad196[0x1a0 - 0x196];
    s32 f1a0;
    s32 f1a4;
    s32 transitionScaleFx12;
    u8 pad1ac[0x1b0 - 0x1ac];
    Sub s1;
    Sub s2;
    u8 pad268[0x270 - 0x268];
    Bits fl270;
    u8 pad274[0x354 - 0x274];
    s16 primaryLineTextObjectIds[10];
    s16 secondaryLineTextObjectIds[10];
    u8 pad37c[0x37c - 0x37c];
    s32 sizeMode, transitionMode;
    u8 pad384[0x388 - 0x384];
    s32 frameStyle;
    Bits fl38c;
} Obj;
typedef struct {
    s32 sizeMode;
    s32 verticalAnchorMode;
    s32 transitionMode;
    s32 frameStyle;
    s16 xPlacementOperand;
    s16 yPlacementOperand;
    u8 widthOperandPixels;
    u8 heightPixels;
    u8 pad16[2];
    s32 titleSelector;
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
    window->sizeMode = parameters->sizeMode;
    window->transitionMode = parameters->transitionMode;
    window->frameStyle = parameters->frameStyle;
    Obj_InitBaseState(window);
    window->fl270.b13 = parameters->f20.b12;
    window->s1.titleSelector = parameters->titleSelector;
    if (window->s1.titleSelector != 0) {
        s32 titlePaletteStrideBytes;
        s32 titleWidthFx12;
        titleDrawState = &window->s1;
        titleTexture = UiTexture_FindWindowTitle(window->s1.titleSelector);
        titleTextureRect = UiTexture_GetWindowTitleRect(window->s1.titleSelector);
        sourceTextureXFx12 = (titleTextureRect ? titleTextureRect->x : 0) << 12;
        sourceTextureYFx12 = (titleTextureRect ? titleTextureRect->y : 0) << 12;
        titleWidthFx12 = (titleTextureRect ? titleTextureRect->w : 0) << 12;
        titleHeightPixels = titleTextureRect ? titleTextureRect->h : 0;
        titleHeightFx12 = titleHeightPixels << 12;
        titleDrawState->textureFormat = titleTexture->b6;
        titleDrawState->textureWidthSizeCode = titleTexture->b10;
        titleDrawState->textureHeightSizeCode = titleTexture->b11;
        titleDrawState->textureAddress = titleTexture->f38;
        q = Obj_GetWindowPaletteIndex();
        titlePaletteStrideBytes = titleTexture->paletteBankStrideBytes;
        titleDrawState->paletteAddress = q * titlePaletteStrideBytes + UiTexture_GetPaletteAddress(titleTexture, 0);
        titleDrawState->textureU0Fx12 = sourceTextureXFx12;
        titleDrawState->textureV0Fx12 = sourceTextureYFx12;
        titleDrawState->textureU1Fx12 = sourceTextureXFx12;
        titleDrawState->textureV1Fx12 = sourceTextureYFx12 + (titleHeightPixels << 12);
        titleDrawState->textureU2Fx12 = sourceTextureXFx12 + titleWidthFx12;
        titleDrawState->textureV2Fx12 = sourceTextureYFx12 + (titleHeightPixels << 12);
        titleDrawState->textureU3Fx12 = sourceTextureXFx12 + titleWidthFx12;
        titleDrawState->textureV3Fx12 = sourceTextureYFx12;
        titleDrawState->xOffsetPixels = 6;
        titleDrawState->yOffsetPixels = 2;
        titleDrawState->w8 = 100;
        titleDrawState->widthFx12 = titleWidthFx12;
        titleDrawState->heightFx12 = titleHeightFx12;
        titleDrawState->h18 = 0x7fff;
        titleDrawState->h1a = 0x7fff;
        titleDrawState->h1c = 0x7fff;
        titleDrawState->h1e = 0x7fff;
        titleDrawState->b20 = 0x1f;
    }
    window->id = gObjManager.list->cnt;
    window->kind = 1;
    switch (window->sizeMode) {
    case 0:
        window->widthPixels = parameters->widthOperandPixels;
        window->heightPixels = parameters->heightPixels;
        break;
    case 1:
        q = parameters->widthOperandPixels;
        if (q <= contentWidthPixels) q = contentWidthPixels;
        window->widthPixels = q + 0x10;
        if (window->s1.titleSelector == 0) window->heightPixels = (contentLineCount << 4) + 8;
        else window->heightPixels = (contentLineCount << 4) + 0x11;
        break;
    case 2:
        q = parameters->widthOperandPixels;
        if (q <= contentWidthPixels) q = contentWidthPixels;
        window->widthPixels = q + 0x10;
        window->heightPixels = parameters->heightPixels;
        break;
    case 3:
        window->widthPixels = parameters->widthOperandPixels;
        if (window->s1.titleSelector == 0) window->heightPixels = (contentLineCount << 4) + 8;
        else window->heightPixels = (contentLineCount << 4) + 0x11;
        break;
    }
    q = parameters->xPlacementOperand;
    if (q != 0x7fff) window->xPosition = q;
    else window->xPosition = (0x100 - window->widthPixels) >> 1;
    q = parameters->yPlacementOperand;
    if (q == 0x7fff) {
        window->yPosition = (0xc0 - window->heightPixels) >> 1;
    } else {
        switch (parameters->verticalAnchorMode) {
        case 0:
        case 1:
            window->yPosition = q;
            break;
        case 2:
        case 3:
            window->yPosition = 0xc0 - window->heightPixels + q;
            break;
        }
    }
    if (window->frameStyle != 1) {
        if (window->frameStyle == 0) {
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
        } else if (window->frameStyle == 2) {
            window->xPosition = 0;
            window->widthPixels = 0x100;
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
        ((Ent *)((u8 *)window + sizedPieceByteOffset + 0x18))->enabled = 1;
        sizeSourceRect = frameTextureRects[i];
        ((Ent *)((u8 *)window + sizedPieceByteOffset + 0x18))->sourceWidthPixels = sizeSourceRect ? sizeSourceRect->w : 0;
        ((Ent *)((u8 *)window + sizedPieceByteOffset + 0x18))->sourceHeightPixels = sizeSourceRect ? sizeSourceRect->h : 0;
        }
        i++;
c1:
        if (i < 9) goto b1;
        i = 0;
        goto c2;
b2:
        if (i != 4) {
            window->framePieces[i].drawWidthPixels = window->framePieces[i].sourceWidthPixels;
            window->framePieces[i].drawHeightPixels = window->framePieces[i].sourceHeightPixels;
        }
        i += 2;
c2:
        if (i < 9) goto b2;
        {
            s16 interiorWidthPixels = window->widthPixels - window->framePieces[0].drawWidthPixels * 2;
            s16 interiorHeightPixels;
            s32 bottomLeftHeightPixels;
            if (interiorWidthPixels < 0) interiorWidthPixels = 0;
            bottomLeftHeightPixels = window->framePieces[6].drawHeightPixels; interiorHeightPixels = window->heightPixels - (window->framePieces[0].drawHeightPixels + bottomLeftHeightPixels);
            if (interiorHeightPixels < 0) {
                window->framePieces[0].drawHeightPixels = window->heightPixels - bottomLeftHeightPixels;
                window->framePieces[2].drawHeightPixels = window->framePieces[0].drawHeightPixels;
                interiorHeightPixels = 0;
            }
            window->framePieces[4].drawWidthPixels = (u8)interiorWidthPixels;
            window->framePieces[4].drawHeightPixels = (u8)interiorHeightPixels;
            window->framePieces[1].drawWidthPixels = (u8)interiorWidthPixels;
            window->framePieces[1].drawHeightPixels = window->framePieces[0].drawHeightPixels;
            window->framePieces[3].drawWidthPixels = window->framePieces[0].drawWidthPixels;
            window->framePieces[3].drawHeightPixels = (u8)interiorHeightPixels;
            window->framePieces[5].drawWidthPixels = window->framePieces[2].drawWidthPixels;
            window->framePieces[5].drawHeightPixels = (u8)interiorHeightPixels;
            window->framePieces[7].drawWidthPixels = (u8)interiorWidthPixels;
            window->framePieces[7].drawHeightPixels = window->framePieces[6].drawHeightPixels;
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
            { u8 nextFramePieceX = window->framePieces[frameColumn - 1 + i * 3].xOffsetPixels + window->framePieces[frameColumn - 1 + i * 3].drawWidthPixels;
            placedPieceByteOffset = framePieceIndex * 0x28;
            *((u8 *)window + placedPieceByteOffset + 0x19) = nextFramePieceX; }
        }
        if (i == 0) *((u8 *)window + placedPieceByteOffset + 0x1a) = 0;
        else *((u8 *)window + placedPieceByteOffset + 0x1a) = window->framePieces[frameColumn + (i - 1) * 3].yOffsetPixels + window->framePieces[frameColumn + (i - 1) * 3].drawHeightPixels;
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
        frameSourceWidthPixels = window->framePieces[i].sourceWidthPixels;
        frameSourceHeightPixels = window->framePieces[i].sourceHeightPixels;
        window->framePieces[i].textureU0Fx12 = sourceTextureXFx12;
        window->framePieces[i].textureV0Fx12 = sourceTextureYFx12;
        window->framePieces[i].textureU1Fx12 = sourceTextureXFx12;
        window->framePieces[i].textureV1Fx12 = sourceTextureYFx12 + (frameSourceHeightPixels << 12);
        window->framePieces[i].textureU2Fx12 = sourceTextureXFx12 + (frameSourceWidthPixels << 12);
        window->framePieces[i].textureV2Fx12 = sourceTextureYFx12 + (frameSourceHeightPixels << 12);
        window->framePieces[i].textureU3Fx12 = sourceTextureXFx12 + (frameSourceWidthPixels << 12);
        window->framePieces[i].textureV3Fx12 = sourceTextureYFx12;
        }
        i++;
c3:
        if (i < 9) goto b3;
        window->frameTextureFormat = frameTexture->b6;
        window->frameTextureWidthSizeCode = frameTexture->b10;
        window->frameTextureHeightSizeCode = frameTexture->b11;
        window->frameTextureAddress = frameTexture->f38;
        q = Obj_GetWindowPaletteIndex();
        framePaletteStrideBytes = frameTexture->paletteBankStrideBytes;
        window->framePaletteAddress = q * framePaletteStrideBytes + UiTexture_GetPaletteAddress(frameTexture, 0);
    }
    Obj_SetUpdateEnabled(window, 0);
    Obj_SetDrawEnabled(window, 0);
    window->transitionCountdown = 0;
    window->f1a0 = 0;
    if (window->transitionMode == 1) window->transitionScaleFx12 = 0;
    else window->transitionScaleFx12 = 0x1000;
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
    window->primaryLineTextObjectIds[i] = -1;
    window->secondaryLineTextObjectIds[i] = -1;
    i++;
clast:
    if (i < 10) goto blast;
    DList_Append(window, gObjManager.list);
    gObjManager.list->cnt++;
    return window;
}
