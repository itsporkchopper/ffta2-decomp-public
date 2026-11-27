#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off

typedef struct {
    u8 p0[0xc]; s32 objectType; u8 p1[0x18c]; s32 choiceHitRects; u8 p2[4]; s32 windowStatus;
    u8 p3[0xc8]; u32 b0 : 1; u32 updateEnabled : 1; u32 drawEnabled : 1; u32 timedTextPauseActive : 1; u32 isCurrent : 1; u32 b5 : 1; u32 closeSoundSuppressed : 1; u32 b7 : 1; u32 b8 : 1; u32 choiceConfirmSoundSuppressed : 1; u32 choiceCancelSoundSuppressed : 1;
} WindowTextChoiceOwnerPrefix;

typedef struct { s32 type; s16 argument; u8 rowIndex; u8 rowByteIndex; } WindowTextControlEntry;
typedef struct { u32 b0 : 1; } F;
typedef struct { u8 choiceCount; u8 initialChoiceIndex; u8 selectedChoiceIndex; u8 markedChoiceIndex; s16 touchConfirmationIndex; s16 touchChoiceIndex; s16 choiceTextObjectIds[4]; F choiceFlags[4]; } WindowChoiceStateView;
typedef struct WindowTextAndChoiceState WindowTextAndChoiceState;
struct WindowTextAndChoiceState {
    WindowTextChoiceOwnerPrefix *window; s32 f4; s32 remainingTextBuffer; s32 nextPageCursor; s32 pageAdvanceMode; s32 state; s32 timer; s32 revealDelayMode;
    u8 controlEntryCount; u8 p21[3];
    WindowTextControlEntry controlEntries[16];
    u8 choiceCount; u8 initialChoiceIndex; u8 selectedChoiceIndex; u8 markedChoiceIndex; s16 touchConfirmationIndex; s16 touchChoiceIndex; s16 choiceTextObjectIds[4]; F choiceFlags[4];
    s32 (*destroyTextCallback)(WindowTextChoiceOwnerPrefix *); s32 (*buildNextPageCallback)(WindowTextChoiceOwnerPrefix *); s32 (*isTextRevealCompleteCallback)(WindowTextChoiceOwnerPrefix *); s32 (*setTextVisibleCallback)(WindowTextChoiceOwnerPrefix *, s32);
    s32 (*isGlyphRevealCompleteCallback)(WindowTextChoiceOwnerPrefix *, u32, u32); s32 (*fastForwardTextCallback)(WindowTextChoiceOwnerPrefix *);
    u32 ownsRemainingTextBuffer : 1; u32 textAdvanceInputSuppressed : 1; u32 choiceCancellationDisabled : 1; u32 cancelButtonAdvancesText : 1; u32 touchTextAdvanceDisabled : 1;
};

extern struct { u8 pausedControlEntryIndex; u8 pad; u16 b; } gObjTimedTextPauseEntryIndex;
extern u32 Pad_GetPressed(void);
extern void Pad_GetRepeat(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *xOut, u8 *yOut);
extern s32 HitRects_HasOtherHitAt(s32 excludedHitRects, u32 xPosition, u32 yPosition);
extern s32 HitRects_FindAt(s32 hitRects, u32 xPosition, u32 yPosition, s32 flagMask);
extern void Sound_PlayMenuEffect(s32 sequenceId);
extern void Obj_SetCurrentById(s32 objectId);
extern void HitRects_Register(s32 hitRects);
extern void HitRects_Unregister(s32 hitRects);
extern void Obj_SetTimedTextPauseFlag(WindowTextChoiceOwnerPrefix *window, s32 paused);
extern s32 Text_GetWindowResumeRequest(void);
extern void Text_SetWindowResumeRequest(s32 resumeRequest);

s32 Obj_StepWindowTextAndChoiceState(WindowTextAndChoiceState *textStateInput)
{
    //DECL
    u8 touchCoordinatesYX[2];
    s32 resumedFromWindowWait;
    s32 controlEntryIndex;
    WindowTextChoiceOwnerPrefix *window;
    s32 b;
    u32 effectiveButtons;
    s32 choiceIndex;
    u32 touchFlags;
    WindowTextAndChoiceState *textState = textStateInput;
    s32 textAdvanceRequested;
    WindowTextControlEntry *controlEntry;
    WindowChoiceStateView *choiceState;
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
        controlEntry = &textState->controlEntries[controlEntryIndex];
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
        if (controlEntryIndex < textState->controlEntryCount) goto b1;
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
        if (textState->choiceCount != 0) {
            textState->state = 7;
            textState->selectedChoiceIndex = textState->initialChoiceIndex;
            Obj_SetCurrentById(*(s32 *)((u8 *)window + 8));
            if (window->choiceHitRects != 0) HitRects_Register(window->choiceHitRects);
            textState->touchConfirmationIndex = textState->selectedChoiceIndex;
            textState->touchChoiceIndex = textState->selectedChoiceIndex;
            break;
        }
        if (window->objectType == 1 && ((F *)((u8 *)textState->window + 0x38c))->b0 == 0) {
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
        if (textState->remainingTextBuffer == 0) {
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
        textState->controlEntries[gObjTimedTextPauseEntryIndex.pausedControlEntryIndex].argument = 0;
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
        choiceState = (WindowChoiceStateView *)&textState->choiceCount;
        if (window->choiceHitRects != 0 && effectiveButtons == 0 && touchFlags != 0) {
            if (Touch_GetPos(&touchCoordinatesYX[1], &touchCoordinatesYX[0]) != 0) {
                if (touchFlags & 1) {
                    choiceIndex = HitRects_FindAt(window->choiceHitRects, touchCoordinatesYX[1], touchCoordinatesYX[0], 1);
                    if (choiceIndex != -1) choiceState->touchChoiceIndex = choiceIndex;
                    if (choiceState->selectedChoiceIndex != choiceState->touchChoiceIndex) {
                        window->windowStatus = (choiceState->selectedChoiceIndex > choiceState->touchChoiceIndex) ? 0xa : 0xb;
                        choiceState->touchConfirmationIndex = -1;
                        effectiveButtons = 0;
                        Sound_PlayMenuEffect(8);
                    }
                } else if (touchFlags & 2) {
                    choiceIndex = HitRects_FindAt(window->choiceHitRects, touchCoordinatesYX[1], touchCoordinatesYX[0], 1);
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
            if (choiceState->choiceFlags[choiceState->selectedChoiceIndex].b0 == 0) {
                HitRects_Unregister(window->choiceHitRects);
                window->choiceHitRects = 0;
                window->windowStatus = 7;
                if (window->choiceConfirmSoundSuppressed == 0) {
                    Sound_PlayMenuEffect(1);
                    *(u32 *)((u8 *)window + 0x270) |= 0x40;
                }
                textState->state = 4;
                break;
            }
            window->windowStatus = 8;
            if (window->choiceConfirmSoundSuppressed == 0) Sound_PlayMenuEffect(10);
        } else if (effectiveButtons & 2) {
            if (textState->choiceCancellationDisabled == 0) {
                HitRects_Unregister(window->choiceHitRects);
                window->choiceHitRects = 0;
                window->windowStatus = 9;
                if (window->choiceCancelSoundSuppressed == 0) {
                    Sound_PlayMenuEffect(4);
                    if (window->objectType == 1) *(u32 *)((u8 *)window + 0x270) |= 0x40;
                }
                textState->state = 4;
                break;
            }
        }
        if (effectiveButtons & 0x40) {
            choiceIndex = choiceState->selectedChoiceIndex;
            if (choiceIndex == 0) choiceIndex = choiceState->choiceCount;
            choiceState->selectedChoiceIndex = choiceIndex - 1;
            choiceState->touchChoiceIndex = ((volatile WindowChoiceStateView *)choiceState)->selectedChoiceIndex;
            choiceState->touchConfirmationIndex = choiceState->touchChoiceIndex;
            Sound_PlayMenuEffect(8);
            window->windowStatus = 10;
        } else if (effectiveButtons & 0x80) {
            if (choiceState->selectedChoiceIndex == choiceState->choiceCount - 1) choiceState->selectedChoiceIndex = 0;
            else choiceState->selectedChoiceIndex = choiceState->selectedChoiceIndex + 1;
            choiceState->touchChoiceIndex = choiceState->selectedChoiceIndex;
            choiceState->touchConfirmationIndex = choiceState->touchChoiceIndex;
            Sound_PlayMenuEffect(8);
            window->windowStatus = 11;
        } else if (effectiveButtons & 0x20) {
            window->windowStatus = 12;
        } else if (effectiveButtons & 0x10) {
            window->windowStatus = 13;
        }
        break;
    }
done:
    return 0;
}
