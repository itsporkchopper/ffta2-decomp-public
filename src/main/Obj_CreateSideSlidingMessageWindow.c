#pragma opt_strength_reduction off
#include "types.h"
#pragma opt_lifetimes off
typedef struct { u16 textureX, textureY, width, height; } SideSlidingWindowTextureRect;
typedef struct { u8 pad0[6]; u8 textureFormat; u8 pad1[9]; u8 textureWidthSizeCode; u8 textureHeightSizeCode; u8 pad2[0x26]; s32 textureAddress; } SideSlidingWindowTexturePrefixView;
typedef struct {
    u8 enabled, offsetX, offsetY, sourceWidth, sourceHeight, drawWidth, drawHeight, a7;
    s32 textureU0Fx12, textureU1Fx12, textureU2Fx12, textureU3Fx12, textureV0Fx12, textureV1Fx12, textureV2Fx12, textureV3Fx12;
} SideSlidingWindowFramePiece;
typedef struct {
    u8 pad0[8];
    u32 id;
    s32 kind;
    s16 windowX;
    s16 windowY;
    u16 windowWidth;
    u8 windowHeight;
    u8 pad17;
    SideSlidingWindowFramePiece framePieces[2];
    u8 pad68[0x180 - 0x68];
    s32 frameTextureFormat, frameTextureWidthSizeCode, frameTextureHeightSizeCode, frameTextureAddress, framePaletteAddress;
    u8 pad194[0x194 - 0x194];
    s16 transitionDelayTicks;
    u8 pad196[0x1a0 - 0x196];
    s32 messageWindowState;
    s32 windowStatusCode;
    s32 frameScaleFx12;
    u8 pad1ac[0x270 - 0x1ac];
    struct { u32 b0 : 1; u32 updateEnabled : 1; u32 drawEnabled : 1; u32 timedTextPauseActive : 1; u32 isCurrent : 1; u32 openSoundSuppressed : 1; u32 closeSoundSuppressed : 1; u32 rest : 25; } windowControlBits;
    u8 pad274[0x350 - 0x274];
    struct { u32 ownsRemainingTextBuffer : 1; u32 textAdvanceInputSuppressed : 1; u32 choiceCancellationDisabled : 1; u32 cancelButtonAdvancesText : 1; u32 rest : 28; } textControlBits;
    s16 lineTextObjectIds[3];
    s16 pad35a;
    s32 placementMode;
    s32 faceTextureEnabled;
} SideSlidingMessageWindowConstructorPrefixView;
typedef struct {
    s32 placementMode;
    s16 verticalOffset;
    s16 pad6;
    s32 faceTextureEnabled;
    s32 revealDelayMode;
    u8 requestedWidth;
    u8 pad11[3];
    struct { u32 textAdvanceInputSuppressed : 1; u32 openSoundSuppressed : 1; u32 closeSoundSuppressed : 1; u32 cancelButtonAdvancesText : 1; u32 rest : 28; } creationControlBits;
} SideSlidingMessageWindowParameters;
typedef struct { u8 pad[4]; struct { u8 pad[8]; s32 nextObjectId; } *objectList; } G;

extern const u8 gObjSideSlidingMessageWindowTextureKeyStorage[];
extern G gObjManager;
extern SideSlidingWindowTexturePrefixView *UiTexture_FindByName(const u8 *);
extern SideSlidingWindowTextureRect *UiTexture_GetRect(SideSlidingWindowTexturePrefixView *, s32);
extern void *Mem_AllocSigned(s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void Obj_InitBaseState(SideSlidingMessageWindowConstructorPrefixView *);
extern void Obj_RequestOpen(SideSlidingMessageWindowConstructorPrefixView *);
extern void DList_Append(SideSlidingMessageWindowConstructorPrefixView *, void *);
extern void Obj_SetMessageWindowText(SideSlidingMessageWindowConstructorPrefixView *, u8 *, s32);
extern s32 UiTexture_GetPaletteAddress(SideSlidingWindowTexturePrefixView *, s32);

s32 Obj_CreateSideSlidingMessageWindow(SideSlidingMessageWindowParameters *inputWindowParams, u8 *inputMessageRecord)
{
    s32 initializationIndex;
    s32 textureUFx12, textureVFx12, sourceWidth, sourceHeight;
    SideSlidingWindowTexturePrefixView *windowTexture;
    SideSlidingWindowTextureRect *firstTextureRect;
    SideSlidingWindowTextureRect *secondTextureRect;
    SideSlidingMessageWindowConstructorPrefixView *window;
    u8 *messageRecord;
    SideSlidingMessageWindowParameters *windowParams;
    messageRecord = inputMessageRecord;
    windowParams = inputWindowParams;
    windowTexture = UiTexture_FindByName(gObjSideSlidingMessageWindowTextureKeyStorage);
    firstTextureRect = UiTexture_GetRect(windowTexture, 0);
    secondTextureRect = UiTexture_GetRect(windowTexture, 1);
    window = (SideSlidingMessageWindowConstructorPrefixView *)Mem_AllocSigned(3, 0x368);
    MI_CpuFill8(window, 0, 0x368);
    window->placementMode = windowParams->placementMode;
    window->faceTextureEnabled = windowParams->faceTextureEnabled;
    Obj_InitBaseState(window);
    window->id = gObjManager.objectList->nextObjectId;
    window->kind = 0;
    if (windowParams->requestedWidth == 0) {
        if (window->faceTextureEnabled != 0) window->windowWidth = messageRecord[0] + 0x54;
        else window->windowWidth = messageRecord[0] + 0x1c;
    } else {
        window->windowWidth = windowParams->requestedWidth;
    }
    if (window->windowWidth < 0x88) window->windowWidth = 0x88;
    window->windowHeight = 0x40;
    switch (window->placementMode) {
    case 0:
        window->windowX = -window->windowWidth;
        window->windowY = windowParams->verticalOffset;
        break;
    case 2:
        window->windowX = -window->windowWidth;
        window->windowY = 0xc0 - window->windowHeight + windowParams->verticalOffset;
        break;
    case 1:
        window->windowX = 0x100;
        window->windowY = windowParams->verticalOffset;
        break;
    case 3:
        window->windowX = 0x100;
        window->windowY = 0xc0 - window->windowHeight + windowParams->verticalOffset;
        break;
    }
    initializationIndex = 0;
    goto c1;
b1:
    window->framePieces[initializationIndex].enabled = 1;
    initializationIndex++;
c1:
    if (initializationIndex < 2) goto b1;
    window->framePieces[0].sourceWidth = secondTextureRect ? secondTextureRect->width : 0;
    window->framePieces[0].sourceHeight = secondTextureRect ? secondTextureRect->height : 0;
    window->framePieces[1].sourceWidth = firstTextureRect ? firstTextureRect->width : 0;
    window->framePieces[1].sourceHeight = firstTextureRect ? firstTextureRect->height : 0;
    window->framePieces[1].drawWidth = window->framePieces[1].sourceWidth;
    window->framePieces[1].drawHeight = window->framePieces[1].sourceHeight;
    window->framePieces[0].drawWidth = window->windowWidth - window->framePieces[1].drawWidth;
    window->framePieces[0].drawHeight = window->framePieces[0].sourceHeight;
    switch (window->placementMode) {
    case 0:
    case 2:
        window->framePieces[0].offsetX = 0;
        window->framePieces[1].offsetX = window->framePieces[0].drawWidth;
        break;
    case 1:
    case 3:
        window->framePieces[0].offsetX = window->framePieces[1].drawWidth;
        window->framePieces[1].offsetX = 0;
        break;
    }
    window->framePieces[0].offsetY = 0;
    window->framePieces[1].offsetY = 0;
    textureUFx12 = (secondTextureRect ? secondTextureRect->textureX : 0) << 12;
    textureVFx12 = (secondTextureRect ? secondTextureRect->textureY : 0) << 12;
    sourceWidth = secondTextureRect ? secondTextureRect->width : 0;
    sourceHeight = secondTextureRect ? secondTextureRect->height : 0;
    window->framePieces[0].textureU0Fx12 = textureUFx12;
    window->framePieces[0].textureU1Fx12 = textureUFx12;
    window->framePieces[0].textureV1Fx12 = textureVFx12 + (sourceHeight << 12);
    window->framePieces[0].textureU2Fx12 = textureUFx12 + (sourceWidth << 12);
    window->framePieces[0].textureV2Fx12 = textureVFx12 + (sourceHeight << 12);
    window->framePieces[0].textureU3Fx12 = textureUFx12 + (sourceWidth << 12);
    window->framePieces[0].textureV3Fx12 = textureVFx12;
    textureUFx12 = (firstTextureRect ? firstTextureRect->textureX : 0) << 12;
    textureVFx12 = (firstTextureRect ? firstTextureRect->textureY : 0) << 12;
    sourceWidth = firstTextureRect ? firstTextureRect->width : 0;
    sourceHeight = firstTextureRect ? firstTextureRect->height : 0;
    window->framePieces[1].textureV0Fx12 = textureVFx12;
    window->framePieces[1].textureV1Fx12 = textureVFx12 + (sourceHeight << 12);
    window->framePieces[1].textureV2Fx12 = textureVFx12 + (sourceHeight << 12);
    window->framePieces[1].textureV3Fx12 = textureVFx12;
    switch (window->placementMode) {
    case 0:
    case 2:
        window->framePieces[1].textureU0Fx12 = textureUFx12 + (sourceWidth << 12);
        window->framePieces[1].textureU1Fx12 = textureUFx12 + (sourceWidth << 12);
        window->framePieces[1].textureU2Fx12 = textureUFx12;
        window->framePieces[1].textureU3Fx12 = textureUFx12;
        break;
    case 1:
    case 3:
        window->framePieces[1].textureU0Fx12 = textureUFx12;
        window->framePieces[1].textureU1Fx12 = textureUFx12;
        window->framePieces[1].textureU2Fx12 = textureUFx12 + (sourceWidth << 12);
        window->framePieces[1].textureU3Fx12 = textureUFx12 + (sourceWidth << 12);
        break;
    }
    window->frameTextureFormat = windowTexture->textureFormat;
    window->frameTextureWidthSizeCode = windowTexture->textureWidthSizeCode;
    window->frameTextureHeightSizeCode = windowTexture->textureHeightSizeCode;
    window->frameTextureAddress = windowTexture->textureAddress;
    window->framePaletteAddress = UiTexture_GetPaletteAddress(windowTexture, 0);
    window->windowControlBits.updateEnabled = 1;
    window->windowControlBits.drawEnabled = 1;
    window->windowControlBits.openSoundSuppressed = windowParams->creationControlBits.openSoundSuppressed;
    window->windowControlBits.closeSoundSuppressed = windowParams->creationControlBits.closeSoundSuppressed;
    window->transitionDelayTicks = 0;
    window->messageWindowState = 0;
    Obj_RequestOpen(window);
    window->frameScaleFx12 = 0x1000;
    initializationIndex = 0;
    goto c3;
b3:
    window->lineTextObjectIds[initializationIndex] = -1;
    initializationIndex++;
c3:
    if (initializationIndex < 3) goto b3;
    DList_Append(window, gObjManager.objectList);
    gObjManager.objectList->nextObjectId++;
    Obj_SetMessageWindowText(window, messageRecord, windowParams->revealDelayMode);
    window->textControlBits.textAdvanceInputSuppressed = windowParams->creationControlBits.textAdvanceInputSuppressed;
    window->textControlBits.cancelButtonAdvancesText = windowParams->creationControlBits.cancelButtonAdvancesText;
    return window->id;
}
