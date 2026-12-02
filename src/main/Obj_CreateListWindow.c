#include "pad.h"
#include "obj_window.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
typedef struct { u16 textureRectX, textureRectY, textureRectWidth, textureRectHeight; } ListTextureRectView;
typedef struct {
    u8 p0[6]; u8 textureFormat; u8 p7[9]; u8 textureWidthSizeCode; u8 textureHeightSizeCode; u16 paletteBankStrideBytes; u8 p14[0x24]; s32 textureAddress;
} ListFrameTextureResourcePrefixView;
typedef struct {
    s16 positionX; s16 positionY; u32 positionZ; u32 initialRevealDelay; u32 encodedTextAddress; u8 pad[0x140]; u8 alpha; u8 p1; s16 vertexColor; u8 p2[8]; u8 visible : 1; u8 ownsTextBuffer : 1; u8 p3[3];
} ListWindowExtraTextParametersView;
extern ObjWindowManager gObjManager;
extern const u8 gObjListWindowThreePieceOverlayLoadTextureNameStorage[], gObjListWindowTwoPieceOverlayLoadTextureNameStorage[];
extern void *UiTexture_FindByName(const u8 *textureName);
extern void *UiTexture_GetRect(void *textureResource, s32 rectangleIndex);
extern void *Mem_AllocSigned(s32 heapId, s32 signedSize);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);



extern ListFrameTextureResourcePrefixView *Obj_GetListFrameTextureRects(ListTextureRectView **textureRectOutputs, s32 frameStyleSelector);
extern void Obj_InitBaseState(ObjWindow *object);
extern s32 Obj_ConfigureListWindowTitleGraphics(ObjListWindow *listWindow, ObjListWindowCreateInfo *titleConfiguration);
extern void Obj_CalculateListWindowWidth(ObjListWindow *listWindow, ObjListWindowCreateInfo *widthConfiguration, u8 *rowInputs, s32 minimumTitleWidthPixels);
extern void Obj_ConfigureListWindowHeightAndPlacement(ObjListWindow *listWindow, ObjListWindowCreateInfo *placementConfiguration);
extern void Obj_FlipListFramePieceHorizontal(ObjListWindow *listWindow, s32 framePieceIndex);
extern void Obj_FlipListFramePieceVertical(ObjListWindow *listWindow, s32 framePieceIndex);
extern s32 Obj_GetWindowPaletteIndex(void);
extern s32 UiTexture_GetPaletteAddress(ListFrameTextureResourcePrefixView *textureResource, s32 paletteIndex);
extern void Obj_SetUpdateEnabled(ObjWindow *object, s32 enabledBitValue);
extern void Obj_SetDrawEnabled(ObjWindow *object, s32 enabledBitValue);
extern void DList_Append(void *object, ObjWindowList *objectList);
extern void Obj_BuildListTextRows(ObjListWindow *listWindow, u8 *rowInputs, ObjListWindowTextRowLayout rowLayout);
extern s32 TextObject_CreateWithGlyphUpload(ListWindowExtraTextParametersView *textParameters);
extern void Obj_SetListWindowTextVisible(ObjListWindow *listWindow, s32 visibilityBitValue);
#define LOOP_BEGIN(n, v) v = 0; goto c##n; b##n:
#define LOOP_END(n, v, st, cond) st; c##n: if (cond) goto b##n;
#define RECT_WIDTH_OR_ZERO(q) ((q) ? (q)->textureRectWidth : 0)
#define RECT_HEIGHT_OR_ZERO(q) ((q) ? (q)->textureRectHeight : 0)
#define RECT_X_OR_ZERO(q) ((q) ? (q)->textureRectX : 0)
#define RECT_Y_OR_ZERO(q) ((q) ? (q)->textureRectY : 0)
s32 Obj_CreateListWindow(ObjListWindowCreateInfo *config, u8 *listData)
{
    s32 i;
    s32 j;
    s32 frameColumn;
    s32 textureTopFixed;
    ObjListWindow *o;
    ListTextureRectView *frameTextureRects[9];
    ListTextureRectView *threePieceOverlayRects[3];
    ListTextureRectView *twoPieceOverlayRects[2];
    ListFrameTextureResourcePrefixView *frameTexture;
    o = UiTexture_FindByName(gObjListWindowThreePieceOverlayLoadTextureNameStorage);
    i = (s32)UiTexture_FindByName(gObjListWindowTwoPieceOverlayLoadTextureNameStorage);
    threePieceOverlayRects[0] = UiTexture_GetRect(o, 0);
    threePieceOverlayRects[1] = UiTexture_GetRect(o, 1);
    threePieceOverlayRects[2] = UiTexture_GetRect(o, 2);
    twoPieceOverlayRects[0] = UiTexture_GetRect((void *)i, 6);
    twoPieceOverlayRects[1] = UiTexture_GetRect((void *)i, 7);
    o = Mem_AllocSigned(3, 0x908);
    MI_CpuFill8(o, 0, 0x908);
    o->extraTextObjectId = -1;
    o->heldInputCallback = Pad_GetHeld;
    o->pressedInputCallback = Pad_GetPressed;
    o->repeatInputCallback = Pad_GetRepeat;
    o->confirmButtonMask = 1;
    o->cancelButtonMask = 2;
    { s32 frameTextureMode = config->frameStyle;
    o->frameStyleSelector = frameTextureMode;
    frameTexture = Obj_GetListFrameTextureRects(frameTextureRects, frameTextureMode); }
    o->outsideTouchCancelDisabled = config->outsideTouchCancelDisabled & 1;
    o->listLayoutMode = config->listLayoutMode;
    o->widthCalculationMode = config->widthMode;
    o->visibilityTransitionMode = config->transitionMode;
    {
        u8 configuredVisibleRows = config->visibleRowCount;
        o->visibleChoiceRowCount = configuredVisibleRows;
        o->rowGlyphDestinations = Mem_AllocSigned(3, (configuredVisibleRows + 2) << 3);
    }
    i = 0;
    goto cx;
bx:
    o->rowGlyphDestinations[i] = -1;
    i++;
cx:
    if (i < (o->visibleChoiceRowCount + 2) * 2) goto bx;
    {
        u32 choiceCount = *listData;
        if (config->initialChoice >= choiceCount) config->initialChoice = choiceCount - 1;
    }
    o->selectedChoice = config->initialChoice;
    if (config->preferredSelectionRow > 0 && config->preferredSelectionRow < config->visibleRowCount) {
        o->selectionRowWithinView = config->preferredSelectionRow;
    } else {
        u32 visibleRowCount = o->visibleChoiceRowCount;
        u32 selectedChoiceIndex = o->selectedChoice;
        if (selectedChoiceIndex < visibleRowCount) {
            o->selectionRowWithinView = selectedChoiceIndex;
        } else {
            s32 choicesFromSelection = *listData - selectedChoiceIndex;
            if (choicesFromSelection < (s32)visibleRowCount) o->selectionRowWithinView = visibleRowCount - choicesFromSelection;
            else o->selectionRowWithinView = 0;
        }
    }
    o->rowScrollState = 0;
    o->base.statusCode = 0;
    o->base.isCurrent = 0;
    if (config->pressedInputCallback) o->pressedInputCallback = config->pressedInputCallback;
    if (config->repeatInputCallback) o->repeatInputCallback = config->repeatInputCallback;
    if (config->heldInputCallback) o->heldInputCallback = config->heldInputCallback;
    Obj_InitBaseState(&o->base);
    {
        s32 titleMinimumWidth = Obj_ConfigureListWindowTitleGraphics(o, config);
        o->base.id = gObjManager.objectList->nextObjectId;
        o->base.kind = 2;
        Obj_CalculateListWindowWidth(o, config, listData, titleMinimumWidth);
    }
    Obj_ConfigureListWindowHeightAndPlacement(o, config);
    LOOP_BEGIN(1, i) {
        o->base.framePieces[i].enabled = 1;
        o->base.framePieces[i].sourceWidthPixels = RECT_WIDTH_OR_ZERO(frameTextureRects[i]);
        o->base.framePieces[i].sourceHeightPixels = RECT_HEIGHT_OR_ZERO(frameTextureRects[i]);
    } LOOP_END(1, i, i++, i < 9)
    LOOP_BEGIN(2, i) {
        if (i != 4) {
            o->base.framePieces[i].drawWidthPixels = o->base.framePieces[i].sourceWidthPixels;
            o->base.framePieces[i].drawHeightPixels = o->base.framePieces[i].sourceHeightPixels;
        }
    } LOOP_END(2, i, i += 2, i < 9)
    {
        s32 frameInnerWidth, frameInnerHeight;
        frameInnerWidth = (s16)(o->base.width - o->base.framePieces[0].drawWidthPixels * 2);
        if (frameInnerWidth < 0) frameInnerWidth = 0;
        frameInnerHeight = (s16)(o->base.height - (o->base.framePieces[0].drawHeightPixels + o->base.framePieces[6].drawHeightPixels));
        if (frameInnerHeight < 0) {
            o->base.framePieces[0].drawHeightPixels = o->base.height - o->base.framePieces[6].drawHeightPixels;
            o->base.framePieces[2].drawHeightPixels = o->base.framePieces[0].drawHeightPixels;
            frameInnerHeight = 0;
        }
        o->base.framePieces[4].drawWidthPixels = frameInnerWidth;
        o->base.framePieces[4].drawHeightPixels = frameInnerHeight;
        o->base.framePieces[1].drawWidthPixels = frameInnerWidth;
        o->base.framePieces[1].drawHeightPixels = o->base.framePieces[0].drawHeightPixels;
        o->base.framePieces[3].drawWidthPixels = o->base.framePieces[0].drawWidthPixels;
        o->base.framePieces[3].drawHeightPixels = frameInnerHeight;
        o->base.framePieces[5].drawWidthPixels = o->base.framePieces[2].drawWidthPixels;
        o->base.framePieces[5].drawHeightPixels = frameInnerHeight;
        o->base.framePieces[7].drawWidthPixels = frameInnerWidth;
        o->base.framePieces[7].drawHeightPixels = o->base.framePieces[6].drawHeightPixels;
    }
    if (o->listLayoutMode == 1) {
        LOOP_BEGIN(3, i) {
            o->base.framePieces[i + 3].drawHeightPixels -= (threePieceOverlayRects[i] == 0 ? 0 : threePieceOverlayRects[i]->textureRectHeight);
        } LOOP_END(3, i, i++, i < 3)
        LOOP_BEGIN(4, i) {
            o->threePieceOverlayQuads[i].sourceWidthPixels = RECT_WIDTH_OR_ZERO(threePieceOverlayRects[i]);
            o->threePieceOverlayQuads[i].sourceHeightPixels = RECT_HEIGHT_OR_ZERO(threePieceOverlayRects[i]);
            o->threePieceOverlayQuads[i].drawWidthPixels = o->base.framePieces[i].drawWidthPixels;
            o->threePieceOverlayQuads[i].drawHeightPixels = o->threePieceOverlayQuads[i].sourceHeightPixels;
        } LOOP_END(4, i, i++, i < 3)
    }
    if (o->listLayoutMode == 2) {
        LOOP_BEGIN(5, i) {
            o->twoPieceOverlayQuads[i].sourceWidthPixels = RECT_WIDTH_OR_ZERO(twoPieceOverlayRects[i]);
            o->twoPieceOverlayQuads[i].drawHeightPixels = o->twoPieceOverlayQuads[i].sourceHeightPixels = RECT_HEIGHT_OR_ZERO(twoPieceOverlayRects[i]);
        } LOOP_END(5, i, i++, i < 2)
        o->twoPieceOverlayQuads[0].drawWidthPixels = o->twoPieceOverlayQuads[0].sourceWidthPixels;
        o->twoPieceOverlayQuads[1].drawWidthPixels = o->base.width - o->twoPieceOverlayQuads[0].sourceWidthPixels;
    }
    LOOP_BEGIN(6, j) {
        frameColumn = 0;
        goto cj;
bj:
        if (frameColumn == 0) o->base.framePieces[frameColumn + j * 3].xOffsetPixels = 0;
        else o->base.framePieces[frameColumn + j * 3].xOffsetPixels = o->base.framePieces[frameColumn - 1 + j * 3].xOffsetPixels + o->base.framePieces[frameColumn - 1 + j * 3].drawWidthPixels;
        if (j == 0) o->base.framePieces[frameColumn + j * 3].yOffsetPixels = 0;
        else o->base.framePieces[frameColumn + j * 3].yOffsetPixels = o->base.framePieces[frameColumn + (j - 1) * 3].yOffsetPixels + o->base.framePieces[frameColumn + (j - 1) * 3].drawHeightPixels;
        frameColumn++;
cj:
        if (frameColumn < 3) goto bj;
    } LOOP_END(6, j, j++, j < 3)
    if (o->listLayoutMode == 1) {
        LOOP_BEGIN(7, i) {
            o->base.framePieces[i + 3].yOffsetPixels += (threePieceOverlayRects[i] == 0 ? 0 : threePieceOverlayRects[i]->textureRectHeight);
            o->base.framePieces[i + 6].yOffsetPixels += (threePieceOverlayRects[i] == 0 ? 0 : threePieceOverlayRects[i]->textureRectHeight);
        } LOOP_END(7, i, i++, i < 3)
        LOOP_BEGIN(8, i) {
            if (i == 0) o->threePieceOverlayQuads[0].xOffsetPixels = 0;
            else o->threePieceOverlayQuads[i].xOffsetPixels = o->threePieceOverlayQuads[i - 1].xOffsetPixels + o->threePieceOverlayQuads[i - 1].drawWidthPixels;
            o->threePieceOverlayQuads[i].yOffsetPixels = o->base.framePieces[0].yOffsetPixels + o->base.framePieces[0].drawHeightPixels;
        } LOOP_END(8, i, i++, i < 3)
    }
    if (o->listLayoutMode == 2) {
        o->twoPieceOverlayQuads[0].xOffsetPixels = 0;
        o->twoPieceOverlayQuads[1].xOffsetPixels = o->twoPieceOverlayQuads[0].drawWidthPixels;
        o->twoPieceOverlayQuads[0].yOffsetPixels = 1;
        o->twoPieceOverlayQuads[1].yOffsetPixels = 1;
    }
    LOOP_BEGIN(9, i) {
        s32 frameTextureLeftFixed;
        ListTextureRectView *frameTextureRect = frameTextureRects[i];
        s32 frameTextureWidth, frameTextureHeight;
        frameTextureLeftFixed = RECT_X_OR_ZERO(frameTextureRect) << 12;
        textureTopFixed = RECT_Y_OR_ZERO(frameTextureRect) << 12;
        frameTextureWidth = o->base.framePieces[i].sourceWidthPixels;
        frameTextureHeight = o->base.framePieces[i].sourceHeightPixels;
        o->base.framePieces[i].textureU[0] = frameTextureLeftFixed;
        o->base.framePieces[i].textureV[0] = textureTopFixed;
        o->base.framePieces[i].textureU[1] = frameTextureLeftFixed;
        o->base.framePieces[i].textureV[1] = textureTopFixed + (frameTextureHeight << 12);
        o->base.framePieces[i].textureU[2] = frameTextureLeftFixed + (frameTextureWidth << 12);
        o->base.framePieces[i].textureV[2] = textureTopFixed + (frameTextureHeight << 12);
        o->base.framePieces[i].textureU[3] = frameTextureLeftFixed + (frameTextureWidth << 12);
        o->base.framePieces[i].textureV[3] = textureTopFixed;
    } LOOP_END(9, i, i++, i < 9)
    LOOP_BEGIN(10, i) {
        s32 threePieceTextureLeftFixed;
        ListTextureRectView *threePieceTextureRect = threePieceOverlayRects[i];
        s32 threePieceTextureWidth, threePieceTextureHeight;
        threePieceTextureLeftFixed = RECT_X_OR_ZERO(threePieceTextureRect) << 12;
        textureTopFixed = RECT_Y_OR_ZERO(threePieceTextureRect) << 12;
        threePieceTextureWidth = o->threePieceOverlayQuads[i].sourceWidthPixels;
        threePieceTextureHeight = o->threePieceOverlayQuads[i].sourceHeightPixels;
        o->threePieceOverlayQuads[i].textureU[0] = threePieceTextureLeftFixed;
        o->threePieceOverlayQuads[i].textureV[0] = textureTopFixed;
        o->threePieceOverlayQuads[i].textureU[1] = threePieceTextureLeftFixed;
        o->threePieceOverlayQuads[i].textureV[1] = textureTopFixed + (threePieceTextureHeight << 12);
        o->threePieceOverlayQuads[i].textureU[2] = threePieceTextureLeftFixed + (threePieceTextureWidth << 12);
        o->threePieceOverlayQuads[i].textureV[2] = textureTopFixed + (threePieceTextureHeight << 12);
        o->threePieceOverlayQuads[i].textureU[3] = threePieceTextureLeftFixed + (threePieceTextureWidth << 12);
        o->threePieceOverlayQuads[i].textureV[3] = textureTopFixed;
    } LOOP_END(10, i, i++, i < 3)
    LOOP_BEGIN(11, i) {
        s32 twoPieceTextureLeftFixed;
        ListTextureRectView *twoPieceTextureRect = twoPieceOverlayRects[i];
        s32 twoPieceTextureWidth, twoPieceTextureHeight;
        twoPieceTextureLeftFixed = RECT_X_OR_ZERO(twoPieceTextureRect) << 12;
        textureTopFixed = RECT_Y_OR_ZERO(twoPieceTextureRect) << 12;
        twoPieceTextureWidth = o->twoPieceOverlayQuads[i].sourceWidthPixels;
        twoPieceTextureHeight = o->twoPieceOverlayQuads[i].sourceHeightPixels;
        o->twoPieceOverlayQuads[i].textureU[0] = twoPieceTextureLeftFixed;
        o->twoPieceOverlayQuads[i].textureV[0] = textureTopFixed;
        o->twoPieceOverlayQuads[i].textureU[1] = twoPieceTextureLeftFixed;
        o->twoPieceOverlayQuads[i].textureV[1] = textureTopFixed + (twoPieceTextureHeight << 12);
        o->twoPieceOverlayQuads[i].textureU[2] = twoPieceTextureLeftFixed + (twoPieceTextureWidth << 12);
        o->twoPieceOverlayQuads[i].textureV[2] = textureTopFixed + (twoPieceTextureHeight << 12);
        o->twoPieceOverlayQuads[i].textureU[3] = twoPieceTextureLeftFixed + (twoPieceTextureWidth << 12);
        o->twoPieceOverlayQuads[i].textureV[3] = textureTopFixed;
    } LOOP_END(11, i, i++, i < 2)
    if (config->frameStyle == 0 && config->transitionMode == 2) {
        LOOP_BEGIN(12, j) { Obj_FlipListFramePieceHorizontal(o, j); } LOOP_END(12, j, j++, j < 9)
        LOOP_BEGIN(13, i) {
            s32 *frameUvSwapBase = (s32 *)((u8 *)o + i * 4);
            s32 swappedTextureU;
            swappedTextureU = frameUvSwapBase[8]; frameUvSwapBase[8] = frameUvSwapBase[0x1c]; frameUvSwapBase[0x1c] = swappedTextureU;
            swappedTextureU = frameUvSwapBase[0x26]; frameUvSwapBase[0x26] = frameUvSwapBase[0x3a]; frameUvSwapBase[0x3a] = swappedTextureU;
            swappedTextureU = frameUvSwapBase[0x44]; frameUvSwapBase[0x44] = frameUvSwapBase[0x58]; frameUvSwapBase[0x58] = swappedTextureU;
        } LOOP_END(13, i, i++, i < 4)
    }
    if (o->frameStyleSelector == 2) {
        Obj_FlipListFramePieceHorizontal(o, 2);
        Obj_FlipListFramePieceHorizontal(o, 5);
        Obj_FlipListFramePieceHorizontal(o, 8);
        Obj_FlipListFramePieceVertical(o, 6);
        Obj_FlipListFramePieceVertical(o, 7);
        Obj_FlipListFramePieceVertical(o, 8);
    }
    o->base.frameTextureFormat = frameTexture->textureFormat;
    o->base.frameTextureWidthSizeCode = frameTexture->textureWidthSizeCode;
    o->base.frameTextureHeightSizeCode = frameTexture->textureHeightSizeCode;
    o->base.frameTextureAddress = frameTexture->textureAddress;
    {
        s32 paletteIndex = Obj_GetWindowPaletteIndex();
        s32 paletteBankStride = frameTexture->paletteBankStrideBytes;
        o->base.framePaletteAddress = paletteIndex * paletteBankStride + UiTexture_GetPaletteAddress(frameTexture, 0);
    }
    Obj_SetUpdateEnabled(&o->base, 0);
    Obj_SetDrawEnabled(&o->base, 0);
    o->base.transitionDelayTicks = 5;
    o->base.lifecycleState = 0;
    if (o->visibilityTransitionMode == 3) o->base.frameScaleFx12 = 0;
    else o->base.frameScaleFx12 = 0x1000;
    o->base.confirmationSoundsSuppressed = config->confirmationSoundsSuppressed;
    o->base.cancellationSoundSuppressed = config->cancellationSoundSuppressed;
    o->base.openSoundSuppressed = config->openSoundSuppressed;
    o->base.closeSoundSuppressed = config->closeSoundSuppressed;
    LOOP_BEGIN(14, i) {
        o->primaryRowTextObjects[i] = 0;
        o->secondaryRowTextObjects[i] = 0;
    } LOOP_END(14, i, i++, i < 0x80)
    DList_Append(o, gObjManager.objectList);
    o->scrollbarEnabled = 0;
    if (o->listLayoutMode == 2) {
        o->scrollbarTrackHeight = o->base.height - 0x17;
    } else if (o->base.titles[0].titleSelector == 0) {
        o->scrollbarTrackHeight = o->base.height - 8;
    } else if (o->frameStyleSelector == 0) {
        o->scrollbarTrackHeight = o->base.height - 0x14;
    } else {
        o->scrollbarTrackHeight = o->base.height - 0x11;
    }
    gObjManager.objectList->nextObjectId++;
    Obj_BuildListTextRows(o, listData, config->textRowLayout);
    if (o->listLayoutMode == 2 && config->extraText != 0) {
        ListWindowExtraTextParametersView extraTextParameters;
        MI_CpuFill8(&extraTextParameters, 0, 0x160);
        extraTextParameters.visible = 1;
        extraTextParameters.alpha = 0x1f;
        extraTextParameters.vertexColor = 0x7fff;
        extraTextParameters.encodedTextAddress = config->extraText;
        extraTextParameters.visible = 1;
        extraTextParameters.positionX = o->base.x + 0xf;
        extraTextParameters.positionY = o->base.y + 1;
        o->extraTextObjectId = TextObject_CreateWithGlyphUpload(&extraTextParameters);
    }
    Obj_SetListWindowTextVisible(o, 0);
    return o->base.id;
}
