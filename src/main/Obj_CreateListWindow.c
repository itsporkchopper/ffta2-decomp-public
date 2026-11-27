#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
typedef struct { u16 textureRectX, textureRectY, textureRectWidth, textureRectHeight; } ListTextureRectView;
typedef struct { u8 b0, pieceOffsetX, pieceOffsetY, sourceWidthPixels, sourceHeightPixels, drawWidthPixels, drawHeightPixels, b7; s32 vertex0TextureU, vertex1TextureU, vertex2TextureU, vertex3TextureU, vertex0TextureV, vertex1TextureV, vertex2TextureV, vertex3TextureV; } ListWindowQuadPieceView;
typedef struct {
    u32 b0 : 1; u32 updateEnabled : 1; u32 drawEnabled : 1; u32 b3 : 1; u32 isCurrent : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1;
    u32 b8 : 1; u32 confirmationSoundsSuppressed : 1; u32 cancellationSoundSuppressed : 1;
} ListWindowControlBitsView;
typedef struct {
    u8 pad0[8];
    s32 objectId, objectKind;
    s16 windowOriginX, windowOriginY;
    u16 windowWidthPixels;
    u8 windowHeightPixels;
    u8 pad17;
    ListWindowQuadPieceView frameQuadPieces[9];
    s32 frameTextureFormat, frameTextureSizeS, frameTextureSizeT, frameTextureAddress, framePaletteAddress;
    u16 transitionDelayTicks;
    u8 pad196[0x1a0 - 0x196];
    s32 listWindowState, listStatusCode, frameScaleFixed;
    u8 pad1ac[4];
    s32 primaryTitleSelector;
    u8 pad1b4[0x270 - 0x1b4];
    ListWindowControlBitsView windowControlBits;
    s32 primaryRowTextObjects[128];
    s32 secondaryRowTextObjects[128];
    s16 extraTextObjectId;
    u8 pad676[2];
    s32 widthCalculationMode, listLayoutMode, visibilityTransitionMode, frameStyleSelector;
    u8 pad688[5];
    u8 visibleChoiceRowCount, selectedChoice, selectionRowWithinView;
    s32 rowScrollState;
    u8 pad694[4];
    u8 scrollbarEnabled, scrollbarTrackHeight;
    u8 pad69a[0x81c - 0x69a];
    s32 rowGlyphUploadBuffers, heldInputCallback, pressedInputCallback, repeatInputCallback;
    u16 confirmButtonMask, cancelButtonMask;
    u8 pad830[4];
    ListWindowQuadPieceView threePieceOverlayQuads[3];
    ListWindowQuadPieceView twoPieceOverlayQuads[2];
    u8 pad8fc[0x907 - 0x8fc];
    u8 outsideTouchCancelDisabled;
} ListWindowCreationView;
typedef struct {
    u8 p0[6]; u8 textureFormat; u8 p7[9]; u8 textureWidthSizeCode; u8 textureHeightSizeCode; u16 paletteBankStrideBytes; u8 p14[0x24]; s32 textureAddress;
} ListFrameTextureResourcePrefixView;
typedef struct { u8 p0[8]; u32 id; } L;
typedef struct { u32 f0; L *list; } G;
typedef struct { s32 secondaryTextAlignmentMode, packedColumnLayoutArguments; } ListTextRowLayoutArgumentWords;
typedef struct {
    s32 configuredListLayoutMode, configuredWidthMode, configuredTransitionMode, placementCornerMode, configuredFrameStyle;
    u8 p14[6];
    u8 configuredVisibleRowCount, configuredInitialChoice;
    s8 preferredSelectionRow;
    u8 p1d[0x2c - 0x1d];
    ListTextRowLayoutArgumentWords textRowLayoutArguments; s32 extraTextString;
    u8 p38[4];
    s32 configuredHeldInputCallback, configuredPressedInputCallback, configuredRepeatInputCallback;
    u32 f48b0 : 1; u32 f48b1 : 1; u32 confirmationSoundsSuppressed : 1; u32 cancellationSoundSuppressed : 1; u32 outsideTouchCancelDisabled : 1;
} ListWindowCreationConfigView;
typedef struct {
    s16 positionX; s16 positionY; u32 positionZ; u32 initialRevealDelay; u32 encodedTextAddress; u8 pad[0x140]; u8 alpha; u8 p1; s16 vertexColor; u8 p2[8]; u8 visible : 1; u8 ownsTextBuffer : 1; u8 p3[3];
} ListWindowExtraTextParametersView;
extern G gObjManager;
extern const u8 gObjListWindowThreePieceOverlayLoadTextureNameStorage[], gObjListWindowTwoPieceOverlayLoadTextureNameStorage[];
extern void *UiTexture_FindByName(const u8 *textureName);
extern void *UiTexture_GetRect(void *textureResource, s32 rectangleIndex);
extern void *Mem_AllocSigned(s32 heapId, s32 signedSize);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 Pad_GetHeld(void);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern ListFrameTextureResourcePrefixView *Obj_GetListFrameTextureRects(ListTextureRectView **textureRectOutputs, s32 frameStyleSelector);
extern void Obj_InitBaseState(ListWindowCreationView *object);
extern s32 Obj_ConfigureListWindowTitleGraphics(ListWindowCreationView *listWindow, ListWindowCreationConfigView *titleConfiguration);
extern void Obj_CalculateListWindowWidth(ListWindowCreationView *listWindow, ListWindowCreationConfigView *widthConfiguration, u8 *rowInputs, s32 minimumTitleWidthPixels);
extern void Obj_ConfigureListWindowHeightAndPlacement(ListWindowCreationView *listWindow, ListWindowCreationConfigView *placementConfiguration);
extern void Obj_FlipListFramePieceHorizontal(ListWindowCreationView *listWindow, s32 framePieceIndex);
extern void Obj_FlipListFramePieceVertical(ListWindowCreationView *listWindow, s32 framePieceIndex);
extern s32 Obj_GetWindowPaletteIndex(void);
extern s32 UiTexture_GetPaletteAddress(ListFrameTextureResourcePrefixView *textureResource, s32 paletteIndex);
extern void Obj_SetUpdateEnabled(ListWindowCreationView *object, s32 enabledBitValue);
extern void Obj_SetDrawEnabled(ListWindowCreationView *object, s32 enabledBitValue);
extern void DList_Append(ListWindowCreationView *object, L *objectList);
extern void Obj_BuildListTextRows(ListWindowCreationView *listWindow, u8 *rowInputs, ListTextRowLayoutArgumentWords rowLayoutArguments);
extern s32 TextObject_CreateWithGlyphUpload(ListWindowExtraTextParametersView *textParameters);
extern void Obj_SetListWindowTextVisible(ListWindowCreationView *listWindow, s32 visibilityBitValue);
#define LB(n, v) v = 0; goto c##n; b##n:
#define LE(n, v, st, cond) st; c##n: if (cond) goto b##n;
#define QW(q) ((q) ? (q)->textureRectWidth : 0)
#define QH(q) ((q) ? (q)->textureRectHeight : 0)
#define QX(q) ((q) ? (q)->textureRectX : 0)
#define QY(q) ((q) ? (q)->textureRectY : 0)
s32 Obj_CreateListWindow(ListWindowCreationConfigView *config, u8 *listData)
{
    s32 i;
    s32 j;
    s32 frameColumn;
    s32 textureTopFixed;
    ListWindowCreationView *o;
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
    o->heldInputCallback = (s32)Pad_GetHeld;
    o->pressedInputCallback = (s32)Pad_GetPressed;
    o->repeatInputCallback = (s32)Pad_GetRepeat;
    o->confirmButtonMask = 1;
    o->cancelButtonMask = 2;
    { s32 frameTextureMode = config->configuredFrameStyle;
    o->frameStyleSelector = frameTextureMode;
    frameTexture = Obj_GetListFrameTextureRects(frameTextureRects, frameTextureMode); }
    o->outsideTouchCancelDisabled = config->outsideTouchCancelDisabled & 1;
    o->listLayoutMode = config->configuredListLayoutMode;
    o->widthCalculationMode = config->configuredWidthMode;
    o->visibilityTransitionMode = config->configuredTransitionMode;
    {
        u8 configuredVisibleRows = config->configuredVisibleRowCount;
        o->visibleChoiceRowCount = configuredVisibleRows;
        o->rowGlyphUploadBuffers = (s32)Mem_AllocSigned(3, (configuredVisibleRows + 2) << 3);
    }
    i = 0;
    goto cx;
bx:
    ((s32 *)o->rowGlyphUploadBuffers)[i] = -1;
    i++;
cx:
    if (i < (o->visibleChoiceRowCount + 2) * 2) goto bx;
    {
        u32 choiceCount = *listData;
        if (config->configuredInitialChoice >= choiceCount) config->configuredInitialChoice = choiceCount - 1;
    }
    o->selectedChoice = config->configuredInitialChoice;
    if (config->preferredSelectionRow > 0 && config->preferredSelectionRow < config->configuredVisibleRowCount) {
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
    o->listStatusCode = 0;
    o->windowControlBits.isCurrent = 0;
    if (config->configuredPressedInputCallback) o->pressedInputCallback = config->configuredPressedInputCallback;
    if (config->configuredRepeatInputCallback) o->repeatInputCallback = config->configuredRepeatInputCallback;
    if (config->configuredHeldInputCallback) o->heldInputCallback = config->configuredHeldInputCallback;
    Obj_InitBaseState(o);
    {
        s32 titleMinimumWidth = Obj_ConfigureListWindowTitleGraphics(o, config);
        o->objectId = gObjManager.list->id;
        o->objectKind = 2;
        Obj_CalculateListWindowWidth(o, config, listData, titleMinimumWidth);
    }
    Obj_ConfigureListWindowHeightAndPlacement(o, config);
    LB(1, i) {
        o->frameQuadPieces[i].b0 = 1;
        o->frameQuadPieces[i].sourceWidthPixels = QW(frameTextureRects[i]);
        o->frameQuadPieces[i].sourceHeightPixels = QH(frameTextureRects[i]);
    } LE(1, i, i++, i < 9)
    LB(2, i) {
        if (i != 4) {
            o->frameQuadPieces[i].drawWidthPixels = o->frameQuadPieces[i].sourceWidthPixels;
            o->frameQuadPieces[i].drawHeightPixels = o->frameQuadPieces[i].sourceHeightPixels;
        }
    } LE(2, i, i += 2, i < 9)
    {
        s32 frameInnerWidth, frameInnerHeight;
        frameInnerWidth = (s16)(o->windowWidthPixels - o->frameQuadPieces[0].drawWidthPixels * 2);
        if (frameInnerWidth < 0) frameInnerWidth = 0;
        frameInnerHeight = (s16)(o->windowHeightPixels - (o->frameQuadPieces[0].drawHeightPixels + o->frameQuadPieces[6].drawHeightPixels));
        if (frameInnerHeight < 0) {
            o->frameQuadPieces[0].drawHeightPixels = o->windowHeightPixels - o->frameQuadPieces[6].drawHeightPixels;
            o->frameQuadPieces[2].drawHeightPixels = o->frameQuadPieces[0].drawHeightPixels;
            frameInnerHeight = 0;
        }
        o->frameQuadPieces[4].drawWidthPixels = frameInnerWidth;
        o->frameQuadPieces[4].drawHeightPixels = frameInnerHeight;
        o->frameQuadPieces[1].drawWidthPixels = frameInnerWidth;
        o->frameQuadPieces[1].drawHeightPixels = o->frameQuadPieces[0].drawHeightPixels;
        o->frameQuadPieces[3].drawWidthPixels = o->frameQuadPieces[0].drawWidthPixels;
        o->frameQuadPieces[3].drawHeightPixels = frameInnerHeight;
        o->frameQuadPieces[5].drawWidthPixels = o->frameQuadPieces[2].drawWidthPixels;
        o->frameQuadPieces[5].drawHeightPixels = frameInnerHeight;
        o->frameQuadPieces[7].drawWidthPixels = frameInnerWidth;
        o->frameQuadPieces[7].drawHeightPixels = o->frameQuadPieces[6].drawHeightPixels;
    }
    if (o->listLayoutMode == 1) {
        LB(3, i) {
            o->frameQuadPieces[i + 3].drawHeightPixels -= (threePieceOverlayRects[i] == 0 ? 0 : threePieceOverlayRects[i]->textureRectHeight);
        } LE(3, i, i++, i < 3)
        LB(4, i) {
            o->threePieceOverlayQuads[i].sourceWidthPixels = QW(threePieceOverlayRects[i]);
            o->threePieceOverlayQuads[i].sourceHeightPixels = QH(threePieceOverlayRects[i]);
            o->threePieceOverlayQuads[i].drawWidthPixels = o->frameQuadPieces[i].drawWidthPixels;
            o->threePieceOverlayQuads[i].drawHeightPixels = o->threePieceOverlayQuads[i].sourceHeightPixels;
        } LE(4, i, i++, i < 3)
    }
    if (o->listLayoutMode == 2) {
        LB(5, i) {
            o->twoPieceOverlayQuads[i].sourceWidthPixels = QW(twoPieceOverlayRects[i]);
            o->twoPieceOverlayQuads[i].drawHeightPixels = o->twoPieceOverlayQuads[i].sourceHeightPixels = QH(twoPieceOverlayRects[i]);
        } LE(5, i, i++, i < 2)
        o->twoPieceOverlayQuads[0].drawWidthPixels = o->twoPieceOverlayQuads[0].sourceWidthPixels;
        o->twoPieceOverlayQuads[1].drawWidthPixels = o->windowWidthPixels - o->twoPieceOverlayQuads[0].sourceWidthPixels;
    }
    LB(6, j) {
        frameColumn = 0;
        goto cj;
bj:
        if (frameColumn == 0) o->frameQuadPieces[frameColumn + j * 3].pieceOffsetX = 0;
        else o->frameQuadPieces[frameColumn + j * 3].pieceOffsetX = o->frameQuadPieces[frameColumn - 1 + j * 3].pieceOffsetX + o->frameQuadPieces[frameColumn - 1 + j * 3].drawWidthPixels;
        if (j == 0) o->frameQuadPieces[frameColumn + j * 3].pieceOffsetY = 0;
        else o->frameQuadPieces[frameColumn + j * 3].pieceOffsetY = o->frameQuadPieces[frameColumn + (j - 1) * 3].pieceOffsetY + o->frameQuadPieces[frameColumn + (j - 1) * 3].drawHeightPixels;
        frameColumn++;
cj:
        if (frameColumn < 3) goto bj;
    } LE(6, j, j++, j < 3)
    if (o->listLayoutMode == 1) {
        LB(7, i) {
            o->frameQuadPieces[i + 3].pieceOffsetY += (threePieceOverlayRects[i] == 0 ? 0 : threePieceOverlayRects[i]->textureRectHeight);
            o->frameQuadPieces[i + 6].pieceOffsetY += (threePieceOverlayRects[i] == 0 ? 0 : threePieceOverlayRects[i]->textureRectHeight);
        } LE(7, i, i++, i < 3)
        LB(8, i) {
            if (i == 0) o->threePieceOverlayQuads[0].pieceOffsetX = 0;
            else o->threePieceOverlayQuads[i].pieceOffsetX = o->threePieceOverlayQuads[i - 1].pieceOffsetX + o->threePieceOverlayQuads[i - 1].drawWidthPixels;
            o->threePieceOverlayQuads[i].pieceOffsetY = o->frameQuadPieces[0].pieceOffsetY + o->frameQuadPieces[0].drawHeightPixels;
        } LE(8, i, i++, i < 3)
    }
    if (o->listLayoutMode == 2) {
        o->twoPieceOverlayQuads[0].pieceOffsetX = 0;
        o->twoPieceOverlayQuads[1].pieceOffsetX = o->twoPieceOverlayQuads[0].drawWidthPixels;
        o->twoPieceOverlayQuads[0].pieceOffsetY = 1;
        o->twoPieceOverlayQuads[1].pieceOffsetY = 1;
    }
    LB(9, i) {
        s32 frameTextureLeftFixed;
        ListTextureRectView *frameTextureRect = frameTextureRects[i];
        s32 frameTextureWidth, frameTextureHeight;
        frameTextureLeftFixed = QX(frameTextureRect) << 12;
        textureTopFixed = QY(frameTextureRect) << 12;
        frameTextureWidth = o->frameQuadPieces[i].sourceWidthPixels;
        frameTextureHeight = o->frameQuadPieces[i].sourceHeightPixels;
        o->frameQuadPieces[i].vertex0TextureU = frameTextureLeftFixed;
        o->frameQuadPieces[i].vertex0TextureV = textureTopFixed;
        o->frameQuadPieces[i].vertex1TextureU = frameTextureLeftFixed;
        o->frameQuadPieces[i].vertex1TextureV = textureTopFixed + (frameTextureHeight << 12);
        o->frameQuadPieces[i].vertex2TextureU = frameTextureLeftFixed + (frameTextureWidth << 12);
        o->frameQuadPieces[i].vertex2TextureV = textureTopFixed + (frameTextureHeight << 12);
        o->frameQuadPieces[i].vertex3TextureU = frameTextureLeftFixed + (frameTextureWidth << 12);
        o->frameQuadPieces[i].vertex3TextureV = textureTopFixed;
    } LE(9, i, i++, i < 9)
    LB(10, i) {
        s32 threePieceTextureLeftFixed;
        ListTextureRectView *threePieceTextureRect = threePieceOverlayRects[i];
        s32 threePieceTextureWidth, threePieceTextureHeight;
        threePieceTextureLeftFixed = QX(threePieceTextureRect) << 12;
        textureTopFixed = QY(threePieceTextureRect) << 12;
        threePieceTextureWidth = o->threePieceOverlayQuads[i].sourceWidthPixels;
        threePieceTextureHeight = o->threePieceOverlayQuads[i].sourceHeightPixels;
        o->threePieceOverlayQuads[i].vertex0TextureU = threePieceTextureLeftFixed;
        o->threePieceOverlayQuads[i].vertex0TextureV = textureTopFixed;
        o->threePieceOverlayQuads[i].vertex1TextureU = threePieceTextureLeftFixed;
        o->threePieceOverlayQuads[i].vertex1TextureV = textureTopFixed + (threePieceTextureHeight << 12);
        o->threePieceOverlayQuads[i].vertex2TextureU = threePieceTextureLeftFixed + (threePieceTextureWidth << 12);
        o->threePieceOverlayQuads[i].vertex2TextureV = textureTopFixed + (threePieceTextureHeight << 12);
        o->threePieceOverlayQuads[i].vertex3TextureU = threePieceTextureLeftFixed + (threePieceTextureWidth << 12);
        o->threePieceOverlayQuads[i].vertex3TextureV = textureTopFixed;
    } LE(10, i, i++, i < 3)
    LB(11, i) {
        s32 twoPieceTextureLeftFixed;
        ListTextureRectView *twoPieceTextureRect = twoPieceOverlayRects[i];
        s32 twoPieceTextureWidth, twoPieceTextureHeight;
        twoPieceTextureLeftFixed = QX(twoPieceTextureRect) << 12;
        textureTopFixed = QY(twoPieceTextureRect) << 12;
        twoPieceTextureWidth = o->twoPieceOverlayQuads[i].sourceWidthPixels;
        twoPieceTextureHeight = o->twoPieceOverlayQuads[i].sourceHeightPixels;
        o->twoPieceOverlayQuads[i].vertex0TextureU = twoPieceTextureLeftFixed;
        o->twoPieceOverlayQuads[i].vertex0TextureV = textureTopFixed;
        o->twoPieceOverlayQuads[i].vertex1TextureU = twoPieceTextureLeftFixed;
        o->twoPieceOverlayQuads[i].vertex1TextureV = textureTopFixed + (twoPieceTextureHeight << 12);
        o->twoPieceOverlayQuads[i].vertex2TextureU = twoPieceTextureLeftFixed + (twoPieceTextureWidth << 12);
        o->twoPieceOverlayQuads[i].vertex2TextureV = textureTopFixed + (twoPieceTextureHeight << 12);
        o->twoPieceOverlayQuads[i].vertex3TextureU = twoPieceTextureLeftFixed + (twoPieceTextureWidth << 12);
        o->twoPieceOverlayQuads[i].vertex3TextureV = textureTopFixed;
    } LE(11, i, i++, i < 2)
    if (config->configuredFrameStyle == 0 && config->configuredTransitionMode == 2) {
        LB(12, j) { Obj_FlipListFramePieceHorizontal(o, j); } LE(12, j, j++, j < 9)
        LB(13, i) {
            s32 *frameUvSwapBase = (s32 *)((u8 *)o + i * 4);
            s32 swappedTextureU;
            swappedTextureU = frameUvSwapBase[8]; frameUvSwapBase[8] = frameUvSwapBase[0x1c]; frameUvSwapBase[0x1c] = swappedTextureU;
            swappedTextureU = frameUvSwapBase[0x26]; frameUvSwapBase[0x26] = frameUvSwapBase[0x3a]; frameUvSwapBase[0x3a] = swappedTextureU;
            swappedTextureU = frameUvSwapBase[0x44]; frameUvSwapBase[0x44] = frameUvSwapBase[0x58]; frameUvSwapBase[0x58] = swappedTextureU;
        } LE(13, i, i++, i < 4)
    }
    if (o->frameStyleSelector == 2) {
        Obj_FlipListFramePieceHorizontal(o, 2);
        Obj_FlipListFramePieceHorizontal(o, 5);
        Obj_FlipListFramePieceHorizontal(o, 8);
        Obj_FlipListFramePieceVertical(o, 6);
        Obj_FlipListFramePieceVertical(o, 7);
        Obj_FlipListFramePieceVertical(o, 8);
    }
    o->frameTextureFormat = frameTexture->textureFormat;
    o->frameTextureSizeS = frameTexture->textureWidthSizeCode;
    o->frameTextureSizeT = frameTexture->textureHeightSizeCode;
    o->frameTextureAddress = frameTexture->textureAddress;
    {
        s32 paletteIndex = Obj_GetWindowPaletteIndex();
        s32 paletteBankStride = frameTexture->paletteBankStrideBytes;
        o->framePaletteAddress = paletteIndex * paletteBankStride + UiTexture_GetPaletteAddress(frameTexture, 0);
    }
    Obj_SetUpdateEnabled(o, 0);
    Obj_SetDrawEnabled(o, 0);
    o->transitionDelayTicks = 5;
    o->listWindowState = 0;
    if (o->visibilityTransitionMode == 3) o->frameScaleFixed = 0;
    else o->frameScaleFixed = 0x1000;
    o->windowControlBits.confirmationSoundsSuppressed = config->confirmationSoundsSuppressed;
    o->windowControlBits.cancellationSoundSuppressed = config->cancellationSoundSuppressed;
    o->windowControlBits.b5 = config->f48b0;
    o->windowControlBits.b6 = config->f48b1;
    LB(14, i) {
        o->primaryRowTextObjects[i] = 0;
        o->secondaryRowTextObjects[i] = 0;
    } LE(14, i, i++, i < 0x80)
    DList_Append(o, gObjManager.list);
    o->scrollbarEnabled = 0;
    if (o->listLayoutMode == 2) {
        o->scrollbarTrackHeight = o->windowHeightPixels - 0x17;
    } else if (o->primaryTitleSelector == 0) {
        o->scrollbarTrackHeight = o->windowHeightPixels - 8;
    } else if (o->frameStyleSelector == 0) {
        o->scrollbarTrackHeight = o->windowHeightPixels - 0x14;
    } else {
        o->scrollbarTrackHeight = o->windowHeightPixels - 0x11;
    }
    gObjManager.list->id++;
    Obj_BuildListTextRows(o, listData, config->textRowLayoutArguments);
    if (o->listLayoutMode == 2 && config->extraTextString != 0) {
        ListWindowExtraTextParametersView extraTextParameters;
        MI_CpuFill8(&extraTextParameters, 0, 0x160);
        extraTextParameters.visible = 1;
        extraTextParameters.alpha = 0x1f;
        extraTextParameters.vertexColor = 0x7fff;
        extraTextParameters.encodedTextAddress = config->extraTextString;
        extraTextParameters.visible = 1;
        extraTextParameters.positionX = o->windowOriginX + 0xf;
        extraTextParameters.positionY = o->windowOriginY + 1;
        o->extraTextObjectId = TextObject_CreateWithGlyphUpload(&extraTextParameters);
    }
    Obj_SetListWindowTextVisible(o, 0);
    return o->objectId;
}
