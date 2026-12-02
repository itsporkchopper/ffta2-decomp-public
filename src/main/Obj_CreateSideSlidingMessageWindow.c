#pragma opt_strength_reduction off
#include "obj_window.h"
#pragma opt_lifetimes off
typedef struct { u16 textureX, textureY, width, height; } SideSlidingWindowTextureRect;
typedef struct { u8 pad0[6]; u8 textureFormat; u8 pad1[9]; u8 textureWidthSizeCode; u8 textureHeightSizeCode; u8 pad2[0x26]; s32 textureAddress; } SideSlidingWindowTexturePrefixView;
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

extern const u8 gObjSideSlidingMessageWindowTextureKeyStorage[];
extern ObjWindowManager gObjManager;
extern SideSlidingWindowTexturePrefixView *UiTexture_FindByName(const u8 *);
extern SideSlidingWindowTextureRect *UiTexture_GetRect(SideSlidingWindowTexturePrefixView *, s32);
extern void *Mem_AllocSigned(s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void Obj_InitBaseState(ObjWindow *);
extern void Obj_RequestOpen(ObjWindow *);
extern void DList_Append(void *, ObjWindowList *);
extern void Obj_SetMessageWindowText(ObjMessageWindow *, u8 *, s32);
extern s32 UiTexture_GetPaletteAddress(SideSlidingWindowTexturePrefixView *, s32);

s32 Obj_CreateSideSlidingMessageWindow(SideSlidingMessageWindowParameters *inputWindowParams, u8 *inputMessageRecord)
{
    s32 initializationIndex;
    s32 textureUFx12, textureVFx12, sourceWidth, sourceHeight;
    SideSlidingWindowTexturePrefixView *windowTexture;
    SideSlidingWindowTextureRect *firstTextureRect;
    SideSlidingWindowTextureRect *secondTextureRect;
    ObjMessageWindow *window;
    u8 *messageRecord;
    SideSlidingMessageWindowParameters *windowParams;
    messageRecord = inputMessageRecord;
    windowParams = inputWindowParams;
    windowTexture = UiTexture_FindByName(gObjSideSlidingMessageWindowTextureKeyStorage);
    firstTextureRect = UiTexture_GetRect(windowTexture, 0);
    secondTextureRect = UiTexture_GetRect(windowTexture, 1);
    window = (ObjMessageWindow *)Mem_AllocSigned(3, 0x368);
    MI_CpuFill8(window, 0, 0x368);
    window->placementMode = windowParams->placementMode;
    window->faceTextureEnabled = windowParams->faceTextureEnabled;
    Obj_InitBaseState(&window->base);
    window->base.id = gObjManager.objectList->nextObjectId;
    window->base.kind = 0;
    if (windowParams->requestedWidth == 0) {
        if (window->faceTextureEnabled != 0) window->base.width = messageRecord[0] + 0x54;
        else window->base.width = messageRecord[0] + 0x1c;
    } else {
        window->base.width = windowParams->requestedWidth;
    }
    if (window->base.width < 0x88) window->base.width = 0x88;
    window->base.height = 0x40;
    switch (window->placementMode) {
    case 0:
        window->base.x = -window->base.width;
        window->base.y = windowParams->verticalOffset;
        break;
    case 2:
        window->base.x = -window->base.width;
        window->base.y = 0xc0 - window->base.height + windowParams->verticalOffset;
        break;
    case 1:
        window->base.x = 0x100;
        window->base.y = windowParams->verticalOffset;
        break;
    case 3:
        window->base.x = 0x100;
        window->base.y = 0xc0 - window->base.height + windowParams->verticalOffset;
        break;
    }
    initializationIndex = 0;
    goto c1;
b1:
    window->base.framePieces[initializationIndex].enabled = 1;
    initializationIndex++;
c1:
    if (initializationIndex < 2) goto b1;
    window->base.framePieces[0].sourceWidthPixels = secondTextureRect ? secondTextureRect->width : 0;
    window->base.framePieces[0].sourceHeightPixels = secondTextureRect ? secondTextureRect->height : 0;
    window->base.framePieces[1].sourceWidthPixels = firstTextureRect ? firstTextureRect->width : 0;
    window->base.framePieces[1].sourceHeightPixels = firstTextureRect ? firstTextureRect->height : 0;
    window->base.framePieces[1].drawWidthPixels = window->base.framePieces[1].sourceWidthPixels;
    window->base.framePieces[1].drawHeightPixels = window->base.framePieces[1].sourceHeightPixels;
    window->base.framePieces[0].drawWidthPixels = window->base.width - window->base.framePieces[1].drawWidthPixels;
    window->base.framePieces[0].drawHeightPixels = window->base.framePieces[0].sourceHeightPixels;
    switch (window->placementMode) {
    case 0:
    case 2:
        window->base.framePieces[0].xOffsetPixels = 0;
        window->base.framePieces[1].xOffsetPixels = window->base.framePieces[0].drawWidthPixels;
        break;
    case 1:
    case 3:
        window->base.framePieces[0].xOffsetPixels = window->base.framePieces[1].drawWidthPixels;
        window->base.framePieces[1].xOffsetPixels = 0;
        break;
    }
    window->base.framePieces[0].yOffsetPixels = 0;
    window->base.framePieces[1].yOffsetPixels = 0;
    textureUFx12 = (secondTextureRect ? secondTextureRect->textureX : 0) << 12;
    textureVFx12 = (secondTextureRect ? secondTextureRect->textureY : 0) << 12;
    sourceWidth = secondTextureRect ? secondTextureRect->width : 0;
    sourceHeight = secondTextureRect ? secondTextureRect->height : 0;
    window->base.framePieces[0].textureU[0] = textureUFx12;
    window->base.framePieces[0].textureU[1] = textureUFx12;
    window->base.framePieces[0].textureV[1] = textureVFx12 + (sourceHeight << 12);
    window->base.framePieces[0].textureU[2] = textureUFx12 + (sourceWidth << 12);
    window->base.framePieces[0].textureV[2] = textureVFx12 + (sourceHeight << 12);
    window->base.framePieces[0].textureU[3] = textureUFx12 + (sourceWidth << 12);
    window->base.framePieces[0].textureV[3] = textureVFx12;
    textureUFx12 = (firstTextureRect ? firstTextureRect->textureX : 0) << 12;
    textureVFx12 = (firstTextureRect ? firstTextureRect->textureY : 0) << 12;
    sourceWidth = firstTextureRect ? firstTextureRect->width : 0;
    sourceHeight = firstTextureRect ? firstTextureRect->height : 0;
    window->base.framePieces[1].textureV[0] = textureVFx12;
    window->base.framePieces[1].textureV[1] = textureVFx12 + (sourceHeight << 12);
    window->base.framePieces[1].textureV[2] = textureVFx12 + (sourceHeight << 12);
    window->base.framePieces[1].textureV[3] = textureVFx12;
    switch (window->placementMode) {
    case 0:
    case 2:
        window->base.framePieces[1].textureU[0] = textureUFx12 + (sourceWidth << 12);
        window->base.framePieces[1].textureU[1] = textureUFx12 + (sourceWidth << 12);
        window->base.framePieces[1].textureU[2] = textureUFx12;
        window->base.framePieces[1].textureU[3] = textureUFx12;
        break;
    case 1:
    case 3:
        window->base.framePieces[1].textureU[0] = textureUFx12;
        window->base.framePieces[1].textureU[1] = textureUFx12;
        window->base.framePieces[1].textureU[2] = textureUFx12 + (sourceWidth << 12);
        window->base.framePieces[1].textureU[3] = textureUFx12 + (sourceWidth << 12);
        break;
    }
    window->base.frameTextureFormat = windowTexture->textureFormat;
    window->base.frameTextureWidthSizeCode = windowTexture->textureWidthSizeCode;
    window->base.frameTextureHeightSizeCode = windowTexture->textureHeightSizeCode;
    window->base.frameTextureAddress = windowTexture->textureAddress;
    window->base.framePaletteAddress = UiTexture_GetPaletteAddress(windowTexture, 0);
    window->base.updateEnabled = 1;
    window->base.drawEnabled = 1;
    window->base.openSoundSuppressed = windowParams->creationControlBits.openSoundSuppressed;
    window->base.closeSoundSuppressed = windowParams->creationControlBits.closeSoundSuppressed;
    window->base.transitionDelayTicks = 0;
    window->base.lifecycleState = 0;
    Obj_RequestOpen(&window->base);
    window->base.frameScaleFx12 = 0x1000;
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
    window->text.textAdvanceInputSuppressed = windowParams->creationControlBits.textAdvanceInputSuppressed;
    window->text.cancelButtonAdvancesText = windowParams->creationControlBits.cancelButtonAdvancesText;
    return window->base.id;
}
