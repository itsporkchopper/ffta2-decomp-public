#pragma opt_strength_reduction off
#include "types.h"
#pragma opt_lifetimes off
typedef struct { u16 textureX, textureY, width, height; } Rect;
typedef struct { u8 pad0[6]; u8 b6; u8 pad1[9]; u8 b10; u8 b11; u8 pad2[0x26]; s32 f38; } Tab;
typedef struct {
    u8 enabled, offsetX, offsetY, sourceWidth, sourceHeight, drawWidth, drawHeight, a7;
    s32 textureU0Fx12, textureU1Fx12, textureU2Fx12, textureU3Fx12, textureV0Fx12, textureV1Fx12, textureV2Fx12, textureV3Fx12;
} Ent;
typedef struct {
    u8 pad0[8];
    u32 id;
    s32 kind;
    s16 windowX;
    s16 windowY;
    u16 windowWidth;
    u8 windowHeight;
    u8 pad17;
    Ent e[2];
    u8 pad68[0x180 - 0x68];
    s32 f180, f184, f188, f18c, f190;
    u8 pad194[0x194 - 0x194];
    s16 x194;
    u8 pad196[0x1a0 - 0x196];
    s32 f1a0;
    s32 f1a4;
    s32 f1a8;
    u8 pad1ac[0x270 - 0x1ac];
    struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 rest : 25; } fl270;
    u8 pad274[0x350 - 0x274];
    struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 rest : 28; } fl350;
    s16 x354[3];
    s16 pad35a;
    s32 f35c;
    s32 f360;
} Obj;
typedef struct {
    s32 placementMode;
    s16 verticalOffset;
    s16 pad6;
    s32 faceTextureEnabled;
    s32 fc;
    u8 requestedWidth;
    u8 pad11[3];
    struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 rest : 28; } f14;
} Par;
typedef struct { u8 pad[4]; struct { u8 pad[8]; s32 cnt; } *list; } G;

extern const u8 gObjSideSlidingMessageWindowTextureKeyStorage[];
extern G gObjManager;
extern Tab *UiTexture_FindByName(const u8 *);
extern Rect *UiTexture_GetRect(Tab *, s32);
extern void *Mem_AllocSigned(s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void Obj_InitBaseState(Obj *);
extern void Obj_RequestOpen(Obj *);
extern void DList_Append(Obj *, void *);
extern void Obj_SetMessageWindowText(Obj *, u8 *, s32);
extern s32 UiTexture_GetPaletteAddress(Tab *, s32);

s32 Obj_CreateSideSlidingMessageWindow(Par *inputWindowParams, u8 *inputMessageRecord)
{
    s32 initializationIndex;
    s32 textureUFx12, textureVFx12, sourceWidth, sourceHeight;
    Tab *windowTexture;
    Rect *firstTextureRect;
    Rect *secondTextureRect;
    Obj *window;
    u8 *messageRecord;
    Par *windowParams;
    messageRecord = inputMessageRecord;
    windowParams = inputWindowParams;
    windowTexture = UiTexture_FindByName(gObjSideSlidingMessageWindowTextureKeyStorage);
    firstTextureRect = UiTexture_GetRect(windowTexture, 0);
    secondTextureRect = UiTexture_GetRect(windowTexture, 1);
    window = (Obj *)Mem_AllocSigned(3, 0x368);
    MI_CpuFill8(window, 0, 0x368);
    window->f35c = windowParams->placementMode;
    window->f360 = windowParams->faceTextureEnabled;
    Obj_InitBaseState(window);
    window->id = gObjManager.list->cnt;
    window->kind = 0;
    if (windowParams->requestedWidth == 0) {
        if (window->f360 != 0) window->windowWidth = messageRecord[0] + 0x54;
        else window->windowWidth = messageRecord[0] + 0x1c;
    } else {
        window->windowWidth = windowParams->requestedWidth;
    }
    if (window->windowWidth < 0x88) window->windowWidth = 0x88;
    window->windowHeight = 0x40;
    switch (window->f35c) {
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
    window->e[initializationIndex].enabled = 1;
    initializationIndex++;
c1:
    if (initializationIndex < 2) goto b1;
    window->e[0].sourceWidth = secondTextureRect ? secondTextureRect->width : 0;
    window->e[0].sourceHeight = secondTextureRect ? secondTextureRect->height : 0;
    window->e[1].sourceWidth = firstTextureRect ? firstTextureRect->width : 0;
    window->e[1].sourceHeight = firstTextureRect ? firstTextureRect->height : 0;
    window->e[1].drawWidth = window->e[1].sourceWidth;
    window->e[1].drawHeight = window->e[1].sourceHeight;
    window->e[0].drawWidth = window->windowWidth - window->e[1].drawWidth;
    window->e[0].drawHeight = window->e[0].sourceHeight;
    switch (window->f35c) {
    case 0:
    case 2:
        window->e[0].offsetX = 0;
        window->e[1].offsetX = window->e[0].drawWidth;
        break;
    case 1:
    case 3:
        window->e[0].offsetX = window->e[1].drawWidth;
        window->e[1].offsetX = 0;
        break;
    }
    window->e[0].offsetY = 0;
    window->e[1].offsetY = 0;
    textureUFx12 = (secondTextureRect ? secondTextureRect->textureX : 0) << 12;
    textureVFx12 = (secondTextureRect ? secondTextureRect->textureY : 0) << 12;
    sourceWidth = secondTextureRect ? secondTextureRect->width : 0;
    sourceHeight = secondTextureRect ? secondTextureRect->height : 0;
    window->e[0].textureU0Fx12 = textureUFx12;
    window->e[0].textureU1Fx12 = textureUFx12;
    window->e[0].textureV1Fx12 = textureVFx12 + (sourceHeight << 12);
    window->e[0].textureU2Fx12 = textureUFx12 + (sourceWidth << 12);
    window->e[0].textureV2Fx12 = textureVFx12 + (sourceHeight << 12);
    window->e[0].textureU3Fx12 = textureUFx12 + (sourceWidth << 12);
    window->e[0].textureV3Fx12 = textureVFx12;
    textureUFx12 = (firstTextureRect ? firstTextureRect->textureX : 0) << 12;
    textureVFx12 = (firstTextureRect ? firstTextureRect->textureY : 0) << 12;
    sourceWidth = firstTextureRect ? firstTextureRect->width : 0;
    sourceHeight = firstTextureRect ? firstTextureRect->height : 0;
    window->e[1].textureV0Fx12 = textureVFx12;
    window->e[1].textureV1Fx12 = textureVFx12 + (sourceHeight << 12);
    window->e[1].textureV2Fx12 = textureVFx12 + (sourceHeight << 12);
    window->e[1].textureV3Fx12 = textureVFx12;
    switch (window->f35c) {
    case 0:
    case 2:
        window->e[1].textureU0Fx12 = textureUFx12 + (sourceWidth << 12);
        window->e[1].textureU1Fx12 = textureUFx12 + (sourceWidth << 12);
        window->e[1].textureU2Fx12 = textureUFx12;
        window->e[1].textureU3Fx12 = textureUFx12;
        break;
    case 1:
    case 3:
        window->e[1].textureU0Fx12 = textureUFx12;
        window->e[1].textureU1Fx12 = textureUFx12;
        window->e[1].textureU2Fx12 = textureUFx12 + (sourceWidth << 12);
        window->e[1].textureU3Fx12 = textureUFx12 + (sourceWidth << 12);
        break;
    }
    window->f180 = windowTexture->b6;
    window->f184 = windowTexture->b10;
    window->f188 = windowTexture->b11;
    window->f18c = windowTexture->f38;
    window->f190 = UiTexture_GetPaletteAddress(windowTexture, 0);
    window->fl270.b1 = 1;
    window->fl270.b2 = 1;
    window->fl270.b5 = windowParams->f14.b1;
    window->fl270.b6 = windowParams->f14.b2;
    window->x194 = 0;
    window->f1a0 = 0;
    Obj_RequestOpen(window);
    window->f1a8 = 0x1000;
    initializationIndex = 0;
    goto c3;
b3:
    window->x354[initializationIndex] = -1;
    initializationIndex++;
c3:
    if (initializationIndex < 3) goto b3;
    DList_Append(window, gObjManager.list);
    gObjManager.list->cnt++;
    Obj_SetMessageWindowText(window, messageRecord, windowParams->fc);
    window->fl350.b1 = windowParams->f14.b0;
    window->fl350.b3 = windowParams->f14.b3;
    return window->id;
}
