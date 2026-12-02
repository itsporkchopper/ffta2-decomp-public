#include "obj_window.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
typedef struct { u16 x, y, w, h; } Rect;
typedef struct { u8 pad0[6]; u8 textureFormat; u8 pad1[9]; u8 textureWidthSizeCode; u8 textureHeightSizeCode; u16 paletteBankStrideBytes; u8 pad2[0x24]; s32 textureAddress; } FramedWindowTexturePrefixView;
typedef struct { u32 openSoundSuppressed : 1; u32 closeSoundSuppressed : 1; u32 textCentered : 1; u32 b3 : 1; u32 b4 : 1; u32 pageAdvanceEnabled : 1; u32 screenOverlayEnabled : 1; u32 confirmationSoundsSuppressed : 1; u32 b8 : 1; u32 useHeap8ForGlyphUpload : 1; u32 b10 : 1; u32 linearGlyphUpload : 1; u32 b12 : 1; u32 b13 : 1; u32 rest : 18; } Bits;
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
    Bits creationControlBits;
} Par;

extern const u8 gObjStandardFramedWindowTextureNameStorage[], gObjFullWidthFramedWindowTextureNameStorage[];
extern ObjWindowManager gObjManager;
extern void *Mem_AllocSigned(s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void Obj_InitBaseState(ObjWindow *);
extern void Obj_SetUpdateEnabled(ObjWindow *, s32);
extern void Obj_SetDrawEnabled(ObjWindow *, s32);
extern FramedWindowTexturePrefixView *UiTexture_FindWindowTitle(s32);
extern Rect *UiTexture_GetWindowTitleRect(s32);
extern s32 Obj_GetWindowPaletteIndex(void);
extern s32 UiTexture_GetPaletteAddress(FramedWindowTexturePrefixView *, s32);
extern void *UiTexture_FindByName(const u8 *);
extern Rect *UiTexture_GetRect(void *, s32);
extern void DList_Append(void *, ObjWindowList *);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
ObjFramedWindow *Obj_CreateFramedWindow(Par *parameters, u32 contentWidthPixels, s32 contentLineCount)
{
    ObjFramedWindow *window;
    s32 sourceTextureXFx12;
    ObjWindowTitle *titleDrawState;
    FramedWindowTexturePrefixView *titleTexture;
    s32 titleHeightPixels;
    s32 sourceTextureYFx12, titleHeightFx12, q, framePaletteStrideBytes;
    Rect *titleTextureRect;
    s32 i, frameColumn, framePieceIndex;
    FramedWindowTexturePrefixView *frameTexture;
    Rect *frameTextureRects[9];
    window = (ObjFramedWindow *)Mem_AllocSigned(3, 0x390);
    MI_CpuFill8(window, 0, 0x390);
    window->sizeMode = parameters->sizeMode;
    window->transitionMode = parameters->transitionMode;
    window->frameStyle = parameters->frameStyle;
    Obj_InitBaseState(&window->base);
    window->base.unk_270_13 = parameters->creationControlBits.b12;
    window->base.titles[0].titleSelector = parameters->titleSelector;
    if (window->base.titles[0].titleSelector != 0) {
        s32 titlePaletteStrideBytes;
        s32 titleWidthFx12;
        titleDrawState = &window->base.titles[0];
        titleTexture = UiTexture_FindWindowTitle(window->base.titles[0].titleSelector);
        titleTextureRect = UiTexture_GetWindowTitleRect(window->base.titles[0].titleSelector);
        sourceTextureXFx12 = (titleTextureRect ? titleTextureRect->x : 0) << 12;
        sourceTextureYFx12 = (titleTextureRect ? titleTextureRect->y : 0) << 12;
        titleWidthFx12 = (titleTextureRect ? titleTextureRect->w : 0) << 12;
        titleHeightPixels = titleTextureRect ? titleTextureRect->h : 0;
        titleHeightFx12 = titleHeightPixels << 12;
        titleDrawState->textureFormat = titleTexture->textureFormat;
        titleDrawState->textureWidthSizeCode = titleTexture->textureWidthSizeCode;
        titleDrawState->textureHeightSizeCode = titleTexture->textureHeightSizeCode;
        titleDrawState->textureAddress = titleTexture->textureAddress;
        q = Obj_GetWindowPaletteIndex();
        titlePaletteStrideBytes = titleTexture->paletteBankStrideBytes;
        titleDrawState->paletteAddress = q * titlePaletteStrideBytes + UiTexture_GetPaletteAddress(titleTexture, 0);
        titleDrawState->textureU[0] = sourceTextureXFx12;
        titleDrawState->textureV[0] = sourceTextureYFx12;
        titleDrawState->textureU[1] = sourceTextureXFx12;
        titleDrawState->textureV[1] = sourceTextureYFx12 + (titleHeightPixels << 12);
        titleDrawState->textureU[2] = sourceTextureXFx12 + titleWidthFx12;
        titleDrawState->textureV[2] = sourceTextureYFx12 + (titleHeightPixels << 12);
        titleDrawState->textureU[3] = sourceTextureXFx12 + titleWidthFx12;
        titleDrawState->textureV[3] = sourceTextureYFx12;
        titleDrawState->xOffsetPixels = 6;
        titleDrawState->yOffsetPixels = 2;
        titleDrawState->depthOffset = 100;
        titleDrawState->widthFx12 = titleWidthFx12;
        titleDrawState->heightFx12 = titleHeightFx12;
        titleDrawState->vertexColors[0] = 0x7fff;
        titleDrawState->vertexColors[1] = 0x7fff;
        titleDrawState->vertexColors[2] = 0x7fff;
        titleDrawState->vertexColors[3] = 0x7fff;
        titleDrawState->polygonAlpha = 0x1f;
    }
    window->base.id = gObjManager.objectList->nextObjectId;
    window->base.kind = 1;
    switch (window->sizeMode) {
    case 0:
        window->base.width = parameters->widthOperandPixels;
        window->base.height = parameters->heightPixels;
        break;
    case 1:
        q = parameters->widthOperandPixels;
        if (q <= contentWidthPixels) q = contentWidthPixels;
        window->base.width = q + 0x10;
        if (window->base.titles[0].titleSelector == 0) window->base.height = (contentLineCount << 4) + 8;
        else window->base.height = (contentLineCount << 4) + 0x11;
        break;
    case 2:
        q = parameters->widthOperandPixels;
        if (q <= contentWidthPixels) q = contentWidthPixels;
        window->base.width = q + 0x10;
        window->base.height = parameters->heightPixels;
        break;
    case 3:
        window->base.width = parameters->widthOperandPixels;
        if (window->base.titles[0].titleSelector == 0) window->base.height = (contentLineCount << 4) + 8;
        else window->base.height = (contentLineCount << 4) + 0x11;
        break;
    }
    q = parameters->xPlacementOperand;
    if (q != 0x7fff) window->base.x = q;
    else window->base.x = (0x100 - window->base.width) >> 1;
    q = parameters->yPlacementOperand;
    if (q == 0x7fff) {
        window->base.y = (0xc0 - window->base.height) >> 1;
    } else {
        switch (parameters->verticalAnchorMode) {
        case 0:
        case 1:
            window->base.y = q;
            break;
        case 2:
        case 3:
            window->base.y = 0xc0 - window->base.height + q;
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
            window->base.x = 0;
            window->base.width = 0x100;
            *(u32 *)&parameters->creationControlBits |= 4;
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
        ((ObjWindowFramePiece *)((u8 *)window + sizedPieceByteOffset + 0x18))->enabled = 1;
        sizeSourceRect = frameTextureRects[i];
        ((ObjWindowFramePiece *)((u8 *)window + sizedPieceByteOffset + 0x18))->sourceWidthPixels = sizeSourceRect ? sizeSourceRect->w : 0;
        ((ObjWindowFramePiece *)((u8 *)window + sizedPieceByteOffset + 0x18))->sourceHeightPixels = sizeSourceRect ? sizeSourceRect->h : 0;
        }
        i++;
c1:
        if (i < 9) goto b1;
        i = 0;
        goto c2;
b2:
        if (i != 4) {
            window->base.framePieces[i].drawWidthPixels = window->base.framePieces[i].sourceWidthPixels;
            window->base.framePieces[i].drawHeightPixels = window->base.framePieces[i].sourceHeightPixels;
        }
        i += 2;
c2:
        if (i < 9) goto b2;
        {
            s16 interiorWidthPixels = window->base.width - window->base.framePieces[0].drawWidthPixels * 2;
            s16 interiorHeightPixels;
            s32 bottomLeftHeightPixels;
            if (interiorWidthPixels < 0) interiorWidthPixels = 0;
            bottomLeftHeightPixels = window->base.framePieces[6].drawHeightPixels; interiorHeightPixels = window->base.height - (window->base.framePieces[0].drawHeightPixels + bottomLeftHeightPixels);
            if (interiorHeightPixels < 0) {
                window->base.framePieces[0].drawHeightPixels = window->base.height - bottomLeftHeightPixels;
                window->base.framePieces[2].drawHeightPixels = window->base.framePieces[0].drawHeightPixels;
                interiorHeightPixels = 0;
            }
            window->base.framePieces[4].drawWidthPixels = (u8)interiorWidthPixels;
            window->base.framePieces[4].drawHeightPixels = (u8)interiorHeightPixels;
            window->base.framePieces[1].drawWidthPixels = (u8)interiorWidthPixels;
            window->base.framePieces[1].drawHeightPixels = window->base.framePieces[0].drawHeightPixels;
            window->base.framePieces[3].drawWidthPixels = window->base.framePieces[0].drawWidthPixels;
            window->base.framePieces[3].drawHeightPixels = (u8)interiorHeightPixels;
            window->base.framePieces[5].drawWidthPixels = window->base.framePieces[2].drawWidthPixels;
            window->base.framePieces[5].drawHeightPixels = (u8)interiorHeightPixels;
            window->base.framePieces[7].drawWidthPixels = (u8)interiorWidthPixels;
            window->base.framePieces[7].drawHeightPixels = window->base.framePieces[6].drawHeightPixels;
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
            ((ObjWindowFramePiece *)((u8 *)window + placedPieceByteOffset + 0x18))->xOffsetPixels = 0;
        } else {
            { u8 nextFramePieceX = window->base.framePieces[frameColumn - 1 + i * 3].xOffsetPixels + window->base.framePieces[frameColumn - 1 + i * 3].drawWidthPixels;
            placedPieceByteOffset = framePieceIndex * 0x28;
            ((ObjWindowFramePiece *)((u8 *)window + placedPieceByteOffset + 0x18))->xOffsetPixels = nextFramePieceX; }
        }
        if (i == 0) ((ObjWindowFramePiece *)((u8 *)window + placedPieceByteOffset + 0x18))->yOffsetPixels = 0;
        else ((ObjWindowFramePiece *)((u8 *)window + placedPieceByteOffset + 0x18))->yOffsetPixels = window->base.framePieces[frameColumn + (i - 1) * 3].yOffsetPixels + window->base.framePieces[frameColumn + (i - 1) * 3].drawHeightPixels;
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
        frameSourceWidthPixels = window->base.framePieces[i].sourceWidthPixels;
        frameSourceHeightPixels = window->base.framePieces[i].sourceHeightPixels;
        window->base.framePieces[i].textureU[0] = sourceTextureXFx12;
        window->base.framePieces[i].textureV[0] = sourceTextureYFx12;
        window->base.framePieces[i].textureU[1] = sourceTextureXFx12;
        window->base.framePieces[i].textureV[1] = sourceTextureYFx12 + (frameSourceHeightPixels << 12);
        window->base.framePieces[i].textureU[2] = sourceTextureXFx12 + (frameSourceWidthPixels << 12);
        window->base.framePieces[i].textureV[2] = sourceTextureYFx12 + (frameSourceHeightPixels << 12);
        window->base.framePieces[i].textureU[3] = sourceTextureXFx12 + (frameSourceWidthPixels << 12);
        window->base.framePieces[i].textureV[3] = sourceTextureYFx12;
        }
        i++;
c3:
        if (i < 9) goto b3;
        window->base.frameTextureFormat = frameTexture->textureFormat;
        window->base.frameTextureWidthSizeCode = frameTexture->textureWidthSizeCode;
        window->base.frameTextureHeightSizeCode = frameTexture->textureHeightSizeCode;
        window->base.frameTextureAddress = frameTexture->textureAddress;
        q = Obj_GetWindowPaletteIndex();
        framePaletteStrideBytes = frameTexture->paletteBankStrideBytes;
        window->base.framePaletteAddress = q * framePaletteStrideBytes + UiTexture_GetPaletteAddress(frameTexture, 0);
    }
    Obj_SetUpdateEnabled(&window->base, 0);
    Obj_SetDrawEnabled(&window->base, 0);
    window->base.transitionDelayTicks = 0;
    window->base.lifecycleState = 0;
    if (window->transitionMode == 1) window->base.frameScaleFx12 = 0;
    else window->base.frameScaleFx12 = 0x1000;
    window->base.unk_270_11 = parameters->creationControlBits.b10;
    window->base.openSoundSuppressed = parameters->creationControlBits.openSoundSuppressed;
    window->base.closeSoundSuppressed = parameters->creationControlBits.closeSoundSuppressed;
    window->base.textCentered = parameters->creationControlBits.textCentered;
    window->base.screenOverlayEnabled = parameters->creationControlBits.screenOverlayEnabled;
    window->base.confirmationSoundsSuppressed = parameters->creationControlBits.confirmationSoundsSuppressed;
    window->base.linearGlyphUpload = parameters->creationControlBits.linearGlyphUpload;
    window->pageAdvanceEnabled = parameters->creationControlBits.pageAdvanceEnabled;
    window->useHeap8ForGlyphUpload = parameters->creationControlBits.useHeap8ForGlyphUpload;
    i = 0;
    goto clast;
blast:
    window->primaryLineTextObjectIds[i] = -1;
    window->secondaryLineTextObjectIds[i] = -1;
    i++;
clast:
    if (i < 10) goto blast;
    DList_Append(window, gObjManager.objectList);
    gObjManager.objectList->nextObjectId++;
    return window;
}
