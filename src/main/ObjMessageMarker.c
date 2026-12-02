#include "obj_window.h"

// linker-alias: gObjTimedTextPauseEntryIndexUnreferencedStorage gObjTimedTextPauseEntryIndex 1 .bss
// linker-alias: gObjMessageMarkerBouncePhase gObjTimedTextPauseEntryIndex 2 .bss
struct {
    u8 pausedControlEntryIndex;
    u8 reserved;
    u16 bouncePhase;
} gObjTimedTextPauseEntryIndex;

#pragma push
#include "pad.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *xOut, u8 *yOut);
extern s32 HitRects_HasOtherHitAt(s32 excludedHitRects, u32 xPosition, u32 yPosition);
extern s32 HitRects_FindAt(s32 hitRects, u32 xPosition, u32 yPosition, s32 flagMask);
extern void Sound_PlayMenuEffect(s32 sequenceId);
extern void Obj_SetCurrentById(s32 objectId);
extern void HitRects_Register(s32 hitRects);
extern void HitRects_Unregister(s32 hitRects);
extern void Obj_SetTimedTextPauseFlag(ObjWindow *window, s32 paused);
extern s32 Text_GetWindowResumeRequest(void);
extern void Text_SetWindowResumeRequest(s32 resumeRequest);

s32 Obj_StepWindowTextAndChoiceState(ObjWindowTextState *textStateInput)
{
    //DECL
    u8 touchCoordinatesYX[2];
    s32 resumedFromWindowWait;
    s32 controlEntryIndex;
    ObjWindow *window;
    s32 b;
    u32 effectiveButtons;
    s32 choiceIndex;
    u32 touchFlags;
    ObjWindowTextState *textState = textStateInput;
    s32 textAdvanceRequested;
    ObjWindowTextControl *controlEntry;
    ObjWindowChoiceState *choiceState;
//ENDDECL
    textAdvanceRequested = 0;
    b = textAdvanceRequested;
    resumedFromWindowWait = 0;
    window = textState->window;
    effectiveButtons = Pad_GetPressed();
    Pad_GetRepeat();
    touchFlags = Touch_GetFlags();
    if (textState->state != 7 && textState->touchTextAdvanceDisabled == 0 && (touchFlags & 4)) {
        if (Touch_GetPos(&touchCoordinatesYX[1], &touchCoordinatesYX[0]) != 0) {
            if (HitRects_HasOtherHitAt(textAdvanceRequested, touchCoordinatesYX[1], touchCoordinatesYX[0]) == 0) effectiveButtons = 1;
        }
    }
    if ((effectiveButtons & 1) || (textState->cancelButtonAdvancesText == 1 && (effectiveButtons & 2))) textAdvanceRequested = 1;
    if (textState->textAdvanceInputSuppressed != 0) { textAdvanceRequested = 0; b = textAdvanceRequested; }
    switch (textState->state) {
    case 0:
        if (textState->timer == -1) return 0;
        textState->timer--;
        if (textState->timer > 0) break;
        textState->timer = -1;
        textState->state = 1;
        textState->setTextVisibleCallback(textState->window, 1);
        break;
    case 1:
    l1:
        controlEntryIndex = 0;
        goto c1;
    b1:
        controlEntry = &textState->controls[controlEntryIndex];
        switch (controlEntry->type) {
        case 6:
            if (controlEntry->argument != 0 && textState->isGlyphRevealCompleteCallback(textState->window, controlEntry->rowIndex, controlEntry->rowByteIndex) != 0) {
                textState->state = 5;
                textState->timer = controlEntry->argument;
                controlEntry->argument = 0;
                Obj_SetTimedTextPauseFlag(window, 1);
                gObjTimedTextPauseEntryIndex.pausedControlEntryIndex = controlEntryIndex;
                goto done;
            }
            break;
        case 14:
            if (controlEntry->argument != 0xff && textState->isGlyphRevealCompleteCallback(textState->window, controlEntry->rowIndex, controlEntry->rowByteIndex) != 0) {
                Sound_PlayMenuEffect(controlEntry->argument + 0x11);
                controlEntry->argument = 0xff;
            }
            break;
        case 9:
            if (controlEntry->argument != 0xff && textState->isGlyphRevealCompleteCallback(textState->window, controlEntry->rowIndex, controlEntry->rowByteIndex) != 0) {
                textState->state = 8;
                controlEntry->argument = 0xff;
                goto s8;
            }
            break;
        }
        controlEntryIndex++;
    c1:
        if (controlEntryIndex < textState->controlCount) goto b1;
        if ((textAdvanceRequested != 0 || b != 0) && textState->fastForwardTextCallback != 0) textState->fastForwardTextCallback(textState->window);
        if (textState->isTextRevealCompleteCallback(textState->window) != 0) {
            textState->state = 2;
            if (textState->pageAdvanceMode == 0) {
                if (resumedFromWindowWait == 0) textState->timer = 0x3c;
                else textState->timer = 1;
            }
        }
        break;
    case 2:
        if (textState->choices.choiceCount != 0) {
            textState->state = 7;
            textState->choices.selectedChoiceIndex = textState->choices.initialChoiceIndex;
            Obj_SetCurrentById(window->id);
            if (window->hitRectStorage != 0) HitRects_Register(window->hitRectStorage);
            textState->choices.touchConfirmationIndex = textState->choices.selectedChoiceIndex;
            textState->choices.touchChoiceIndex = textState->choices.selectedChoiceIndex;
            break;
        }
        if (window->kind == 1 && ((ObjFramedWindow *)textState->window)->pageAdvanceEnabled == 0) {
            textState->timer = 0;
            break;
        }
        switch (textState->pageAdvanceMode) {
        case 0:
            textState->timer--;
            if (textState->timer != 0) break;
            textState->timer = -1;
            textState->destroyTextCallback(textState->window);
            textState->state = 3;
            break;
        case 1:
            if (textAdvanceRequested == 0 && b == 0) break;
            textState->destroyTextCallback(textState->window);
            textState->state = 3;
            break;
        case 2:
            if (textAdvanceRequested == 0) break;
            textState->destroyTextCallback(textState->window);
            textState->state = 3;
            break;
        }
        break;
    case 3:
        if (textState->textBuffer == 0) {
            textState->state = 4;
            break;
        }
        textState->buildNextPageCallback(textState->window);
        textState->timer = 10;
        textState->state = 0;
        break;
    case 4:
        return 1;
    case 5:
        textState->timer--;
        if (textState->timer != 0) break;
        textState->timer = -1;
        textState->state = 1;
        Obj_SetTimedTextPauseFlag(window, 0);
        textState->controls[gObjTimedTextPauseEntryIndex.pausedControlEntryIndex].argument = 0;
        break;
    case 8:
    s8:
        if (Text_GetWindowResumeRequest() != 0) {
            resumedFromWindowWait = 1;
            textState->state = resumedFromWindowWait;
            Text_SetWindowResumeRequest(0);
            goto l1;
        }
        break;
    case 7:
        if (window->isCurrent == 0) break;
        choiceState = (ObjWindowChoiceState *)&textState->choices;
        if (window->hitRectStorage != 0 && effectiveButtons == 0 && touchFlags != 0) {
            if (Touch_GetPos(&touchCoordinatesYX[1], &touchCoordinatesYX[0]) != 0) {
                if (touchFlags & 1) {
                    choiceIndex = HitRects_FindAt(window->hitRectStorage, touchCoordinatesYX[1], touchCoordinatesYX[0], 1);
                    if (choiceIndex != -1) choiceState->touchChoiceIndex = choiceIndex;
                    if (choiceState->selectedChoiceIndex != choiceState->touchChoiceIndex) {
                        window->statusCode = (choiceState->selectedChoiceIndex > choiceState->touchChoiceIndex) ? 0xa : 0xb;
                        choiceState->touchConfirmationIndex = -1;
                        effectiveButtons = 0;
                        Sound_PlayMenuEffect(8);
                    }
                } else if (touchFlags & 2) {
                    choiceIndex = HitRects_FindAt(window->hitRectStorage, touchCoordinatesYX[1], touchCoordinatesYX[0], 1);
                    if (choiceIndex == -1) effectiveButtons = 2;
                    else if (choiceIndex == choiceState->touchConfirmationIndex) effectiveButtons = 1;
                    else {
                        choiceState->touchChoiceIndex = choiceIndex;
                        effectiveButtons = 0;
                        choiceState->touchConfirmationIndex = choiceState->touchChoiceIndex;
                    }
                }
            }
            choiceState->selectedChoiceIndex = choiceState->touchChoiceIndex;
        }
        if (effectiveButtons & 1) {
            if (choiceState->choiceFlags[choiceState->selectedChoiceIndex].confirmationDisabled == 0) {
                HitRects_Unregister(window->hitRectStorage);
                window->hitRectStorage = 0;
                window->statusCode = 7;
                if (window->confirmationSoundsSuppressed == 0) {
                    Sound_PlayMenuEffect(1);
                    window->closeSoundSuppressed = 1;
                }
                textState->state = 4;
                break;
            }
            window->statusCode = 8;
            if (window->confirmationSoundsSuppressed == 0) Sound_PlayMenuEffect(10);
        } else if (effectiveButtons & 2) {
            if (textState->choiceCancellationDisabled == 0) {
                HitRects_Unregister(window->hitRectStorage);
                window->hitRectStorage = 0;
                window->statusCode = 9;
                if (window->cancellationSoundSuppressed == 0) {
                    Sound_PlayMenuEffect(4);
                    if (window->kind == 1) window->closeSoundSuppressed = 1;
                }
                textState->state = 4;
                break;
            }
        }
        if (effectiveButtons & 0x40) {
            choiceIndex = choiceState->selectedChoiceIndex;
            if (choiceIndex == 0) choiceIndex = choiceState->choiceCount;
            choiceState->selectedChoiceIndex = choiceIndex - 1;
            choiceState->touchChoiceIndex = ((volatile ObjWindowChoiceState *)choiceState)->selectedChoiceIndex;
            choiceState->touchConfirmationIndex = choiceState->touchChoiceIndex;
            Sound_PlayMenuEffect(8);
            window->statusCode = 10;
        } else if (effectiveButtons & 0x80) {
            if (choiceState->selectedChoiceIndex == choiceState->choiceCount - 1) choiceState->selectedChoiceIndex = 0;
            else choiceState->selectedChoiceIndex = choiceState->selectedChoiceIndex + 1;
            choiceState->touchChoiceIndex = choiceState->selectedChoiceIndex;
            choiceState->touchConfirmationIndex = choiceState->touchChoiceIndex;
            Sound_PlayMenuEffect(8);
            window->statusCode = 11;
        } else if (effectiveButtons & 0x20) {
            window->statusCode = 12;
        } else if (effectiveButtons & 0x10) {
            window->statusCode = 13;
        }
        break;
    }
done:
    return 0;
}
#pragma pop

void Obj_ResetMessageMarkerBouncePhase(void)
{
    gObjTimedTextPauseEntryIndex.bouncePhase = 0;
}

#pragma push
#pragma optimization_level 2
#define R(a) (*(vu32 *)(a))
#define REG(a) (*(vu32 *)(a))
static inline void G3_TexImageParam(u32 textureFormat, u32 textureCoordinateGenerationMode, u32 textureWidthSizeCode, u32 textureHeightSizeCode, u32 repeatFlags, u32 flip, u32 pl0, u32 textureAddress)
{ REG(0x40004a8) = (textureAddress >> 3) | (textureFormat << 26) | (textureCoordinateGenerationMode << 30) | (textureWidthSizeCode << 20) | (textureHeightSizeCode << 23) | (repeatFlags << 16) | (flip << 18) | (pl0 << 29); }
static inline void G3_TexPlttBase(u32 paletteAddress, u32 textureFormat) { REG(0x40004ac) = paletteAddress >> (4 - (textureFormat == 2)); }
static inline void G3_PolygonAttr(u32 light, u32 mode, u32 cull, u32 id, u32 alpha, u32 misc)
{ REG(0x40004a4) = light | (mode << 4) | (cull << 6) | misc | (id << 24) | (alpha << 16); }
static inline void G3_Color(u32 c) { REG(0x4000480) = c; }
static inline void G3_MtxMode(u32 m) { REG(0x4000440) = m; }
static inline void G3_PushMtx(void) { REG(0x4000444) = 0; }
static inline void G3_PopMtx(s32 n) { REG(0x4000448) = n; }
static inline void G3_Translate(s32 x, s32 y, s32 z) { REG(0x4000470) = x; REG(0x4000470) = y; REG(0x4000470) = z; }
static inline void G3_Begin(u32 p) { REG(0x4000500) = p; }
static inline void G3_End(void) { REG(0x4000504) = 0; }
#define G3_TexCoord(s, t) (REG(0x4000488) = (u32)(u16)(s16)((s32)(s) >> 8) | ((u32)(u16)(s16)((s32)(t) >> 8) << 16))
#define G3_Vtx(x, y, z) (REG(0x400048c) = (u32)(u16)(s16)(x) | ((u32)(u16)(s16)(y) << 16), REG(0x400048c) = (u32)(u16)(s16)(z))


extern u8 gObjBouncingMessageMarkerTextureNameStorage[];
extern const s16 gFxSinCosTable[8192];
extern u8 *UiTexture_FindByName(void *textureName);
extern u16 *UiTexture_GetRect(u8 *texture, s32 rectIndex);
extern s32 UiTexture_GetPaletteAddress(u8 *texture, s32 paletteIndex);


void Obj_DrawBouncingMessageMarker(ObjWindow *window, s32 faceTextureEnabled, s32 placementMode)
{
    u8 *markerTexture;
    u16 *markerTextureRect;
    s32 textureUFx12;
    s32 textureVFx12;
    s32 textureWidthFx12;
    s32 textureHeightPixels;
    u32 markerHorizontalInset;
    enum { OFF_MIN = (-2147483647 - 1), OFF_MAX = 2147483647 } faceReservedWidth;
    s32 bounceSineFx12;
    s32 bouncePhase;
    enum { V_MIN = (-2147483647 - 1), V_MAX = 2147483647 } bounceOffsetFx12;
    u32 textureFormat;
    u32 textureWidthSizeCode;
    u32 textureHeightSizeCode;
    u32 textureAddress;
    u32 paletteByteOffset;
    u32 paletteAddress;
    s32 markerTranslationX;
    s32 markerTranslationY;

    markerTexture = UiTexture_FindByName(gObjBouncingMessageMarkerTextureNameStorage);
    markerTextureRect = UiTexture_GetRect(markerTexture, 2);
    textureUFx12 = (markerTextureRect ? markerTextureRect[0] : 0) << 12;
    textureVFx12 = (markerTextureRect ? markerTextureRect[1] : 0) << 12;
    textureWidthFx12 = (markerTextureRect ? markerTextureRect[2] : 0) << 12;
    textureHeightPixels = markerTextureRect ? markerTextureRect[3] : 0;
    textureWidthSizeCode = markerTexture[0x10];
    textureAddress = *(u32 *)(markerTexture + 0x38);
    textureFormat = markerTexture[6];
    textureHeightSizeCode = markerTexture[0x11];
    paletteByteOffset = *(u16 *)(markerTexture + 0x12);
    paletteAddress = UiTexture_GetPaletteAddress(markerTexture, 0);
    paletteAddress += paletteByteOffset;
    faceReservedWidth = 0;
    markerHorizontalInset = faceReservedWidth;
    G3_TexImageParam(textureFormat, 0, textureWidthSizeCode, textureHeightSizeCode, 0, 0, 1, textureAddress);
    R(0x40004a4) = 0x1f00c0;
    G3_TexPlttBase(paletteAddress, textureFormat);
    R(0x4000480) = 0x7fff;
    R(0x4000444) = 0;
    if (faceTextureEnabled != 0) faceReservedWidth = 0x40;
    if (placementMode == 1 || placementMode == 3) markerHorizontalInset = 0x14;
    else markerHorizontalInset = (u8)(markerHorizontalInset + faceReservedWidth);
    gObjTimedTextPauseEntryIndex.bouncePhase += 0x7d0;
    bouncePhase = gObjTimedTextPauseEntryIndex.bouncePhase;
    bounceSineFx12 = gFxSinCosTable[(bouncePhase >> 4) * 2];
    bounceOffsetFx12 = (s32)(((s64)(bounceSineFx12 + 0x1000) * 0x1800 + 0x800) >> 12);
    markerTranslationX = markerHorizontalInset + (window->x + ((s32)window->width - faceReservedWidth - 0x14) / 2) - (textureWidthFx12 >> 13);
    markerTranslationY = window->y + 0x32 + ((bounceOffsetFx12 >> 12) & 0xff);
    R(0x4000470) = markerTranslationX;
    R(0x4000470) = markerTranslationY;
    R(0x4000470) = 0x800 - 0x990;
    R(0x4000500) = 1;
    G3_TexCoord(textureUFx12, textureVFx12);
    G3_Vtx(0, 0, 0);
    G3_TexCoord(textureUFx12, textureVFx12 + (textureHeightPixels << 12));
    G3_Vtx(0, 16, 0);
    G3_TexCoord(textureUFx12 + textureWidthFx12, textureVFx12 + (textureHeightPixels << 12));
    G3_Vtx(16, 16, 0);
    G3_TexCoord(textureUFx12 + textureWidthFx12, textureVFx12);
    G3_Vtx(16, 0, 0);
    R(0x4000504) = 0;
    R(0x4000448) = 1;
}
#pragma pop
