#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off

typedef struct { u32 applyGroupRestrictions : 1; } B1;
typedef struct { s32 applyGroupRestrictions : 1; } B2;
typedef struct { u8 childRequestIndex, delayFrames; } UiMessageIndexChildSequenceStep;
typedef struct { u8 stepCount; UiMessageIndexChildSequenceStep openSteps[3]; UiMessageIndexChildSequenceStep closeSteps[3]; } UiMessageIndexChildSequenceSpec;
typedef struct {
    s32 f0; s32 f4; s32 f8; s32 fc; s16 xPosition; s16 yPosition; u8 b14; u8 b15; u8 pad16[2];
    s32 f18; s32 f1c; u32 f20;
} UiMessageIndexTextWindowParameters;
typedef struct {
    u8 pad0[4]; s32 f4; s32 f8; u8 padc[4]; s32 f10; s16 xPosition; s16 yPosition; s16 h18; u8 b1a; u8 b1b;
    u8 pad1c[4]; u32 f20; s32 f24; u8 pad28[0x20]; u32 f48;
} UiMessageIndexChoiceWindowParameters;
typedef struct {
    u8 pad0[0x7c];
    u8 flowState;
    u8 lifecyclePhase;
    u8 selectedMessageIndex;
    u8 messageIndexCount;
    u8 messageIndexStorage[0x44];
    s32 exitDelayFrames;
    u32 fc8;
    s32 childSequenceHost;
    s32 confirmationRequest;
    s32 resourceLoadRequest;
} UiMessageIndexSelectionWindowView;
typedef struct { s32 messageId; s32 f4; s32 f8; } UiMessageIndexSelectionMessage;

extern struct { u8 pad[0x38]; UiMessageIndexSelectionWindowView *f38; } gUiWindows;
extern const char gUiWindowMessageIndexSelectionLoadDescriptors[];
extern const u8 gUiWindowMessageIndexSelectionRestrictedIndicesStorage[];
extern const u16 gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage[];
extern char abs_000007cd[];
extern char abs_00000171[];
extern void MI_CpuCopy8(s32, void *, s32);
extern s32 MenuWidget_PassesMessageIndexSelectionGroupGate(void);
extern s32 SaveData_GetFlag(s32);
extern s32 ResourceLoad_Start(const char *, s32, UiMessageIndexSelectionWindowView *);
extern void UiObj_SetRect(UiMessageIndexSelectionWindowView *, s32, s32, s32, s32);
extern s32 MenuWidget_CollectFlagEnabledMessageIndicesOrDefault(void *, s32);
extern s32 UiWindow_CreateChildRequestSequenceHost(UiMessageIndexSelectionWindowView *, UiMessageIndexChildSequenceSpec *);
extern void UiObj_ShowTree(UiMessageIndexSelectionWindowView *);
extern void ResourceLoad_RequestDestroy(s32);
extern void UiObj_RequestDestroy(UiMessageIndexSelectionWindowView *);
extern void UiWindow_UpdateMessageIndexSelectionSequence(UiMessageIndexSelectionWindowView *);
extern void MI_CpuFill8(void *, s32, s32);
extern u8 UiWindow_CalculateConsecutiveMessageWidth(u32, s32);
extern s32 MenuWidget_HasMessageIndexSelectionRestriction(s32);
extern s32 EventScript_GetSceneResourceEntryId(void);
extern void SaveData_SetByteVariable(s32, s32);
extern void SaveData_SetSelectedMessageIndex(s32);
extern void MenuWidget_SetEntryResultBonusSelector(s32);
extern void Sound_PlayMenuExtEffect(s32);
extern s32 MenuGraphics_PollLowerSubDisplayTextTransition(void);
extern void MenuGraphics_StartLowerSubDisplayTextTransition(u16);
extern void UiWindow_AdvanceChildSequenceWaitCommand(void);
extern void UiWindow_OpenMessageIndexSelectionPrompt(UiMessageIndexSelectionWindowView *, s32, s32);
extern s32 Stub_ReturnZero(UiMessageIndexSelectionWindowView *, s32);

s32 UiWindow_HandleMessageIndexSelectionMessage(UiMessageIndexSelectionWindowView *window, UiMessageIndexSelectionMessage *message)
{
    switch (message->messageId) {
    case 1:
        MI_CpuCopy8(message->f4, (u8 *)window + 0xd8, 8);
        window->flowState = 0;
        window->lifecyclePhase = 0;
        window->fc8 = 0;
        window->confirmationRequest = 0;
        if (MenuWidget_PassesMessageIndexSelectionGroupGate() == 0) {
            ((B1 *)&window->fc8)->applyGroupRestrictions = 1;
        }
        if (SaveData_GetFlag((s32)abs_000007cd) != 0) {
            ((B1 *)&window->fc8)->applyGroupRestrictions = 1;
        }
        window->resourceLoadRequest = ResourceLoad_Start(gUiWindowMessageIndexSelectionLoadDescriptors, 4, window);
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        gUiWindows.f38 = window;
        break;
    case 7:
        if (window->lifecyclePhase == 0) {
            UiMessageIndexChildSequenceSpec sequenceSpec;
            window->messageIndexCount = MenuWidget_CollectFlagEnabledMessageIndicesOrDefault(&window->messageIndexStorage[0], 0x41);
            sequenceSpec.stepCount = 0;
            sequenceSpec.openSteps[sequenceSpec.stepCount].childRequestIndex = 0;
            sequenceSpec.openSteps[sequenceSpec.stepCount].delayFrames = 0;
            sequenceSpec.closeSteps[sequenceSpec.stepCount].childRequestIndex = 0;
            sequenceSpec.closeSteps[sequenceSpec.stepCount].delayFrames = 0;
            sequenceSpec.stepCount++;
            sequenceSpec.openSteps[sequenceSpec.stepCount].childRequestIndex = 1;
            sequenceSpec.openSteps[sequenceSpec.stepCount].delayFrames = 0xf;
            sequenceSpec.closeSteps[sequenceSpec.stepCount].childRequestIndex = 1;
            sequenceSpec.closeSteps[sequenceSpec.stepCount].delayFrames = 0;
            sequenceSpec.stepCount++;
            sequenceSpec.openSteps[sequenceSpec.stepCount].childRequestIndex = 2;
            sequenceSpec.openSteps[sequenceSpec.stepCount].delayFrames = 0xf;
            sequenceSpec.closeSteps[sequenceSpec.stepCount].childRequestIndex = 2;
            sequenceSpec.closeSteps[sequenceSpec.stepCount].delayFrames = 0;
            sequenceSpec.stepCount++;
            window->childSequenceHost = UiWindow_CreateChildRequestSequenceHost(window, &sequenceSpec);
            window->flowState = 1;
            window->lifecyclePhase = 1;
            UiObj_ShowTree(window);
        } else {
            if (window->resourceLoadRequest != 0) {
                ResourceLoad_RequestDestroy(window->resourceLoadRequest);
                window->resourceLoadRequest = 0;
            }
            window->flowState = 6;
            UiObj_RequestDestroy(window);
            window->lifecyclePhase = 3;
        }
        break;
    case 8:
        if (window->lifecyclePhase == 1) {
            UiWindow_UpdateMessageIndexSelectionSequence(window);
        }
        break;
    case 0x12:
        switch (message->f4) {
        case 0: {
            UiMessageIndexTextWindowParameters *promptTextParameters = (UiMessageIndexTextWindowParameters *)message->f8;
            MI_CpuFill8(promptTextParameters, 0, 0x24);
            promptTextParameters->f0 = 1;
            promptTextParameters->f4 = 0;
            promptTextParameters->f8 = 0;
            promptTextParameters->fc = 0;
            promptTextParameters->f18 = 0;
            promptTextParameters->f1c = 1;
            promptTextParameters->f20 |= 8;
            promptTextParameters->xPosition = 0x7fff;
            promptTextParameters->yPosition = 0x7fff;
            promptTextParameters->f4 = 0;
            promptTextParameters->f8 = 1;
            promptTextParameters->f0 = 2;
            promptTextParameters->b14 = 0xc8;
            promptTextParameters->b15 = 0x18;
            promptTextParameters->yPosition = 3;
            promptTextParameters->f20 |= 6;
            return 0x909a;
        }
        case 1: {
            UiMessageIndexChoiceWindowParameters *choiceWindowParameters = (UiMessageIndexChoiceWindowParameters *)message->f8;
            s32 v;
            s32 three;
            s32 z;
            s32 two;
            MI_CpuFill8(choiceWindowParameters, 0, 0x4c);
            z = 0;
            choiceWindowParameters->f20 = z;
            three = 3;
            choiceWindowParameters->f24 = z;
            two = 2;
            choiceWindowParameters->f4 = three;
            choiceWindowParameters->f8 = three;
            v = 0x90;
            choiceWindowParameters->f10 = two;
            choiceWindowParameters->h18 = v;
            choiceWindowParameters->xPosition = (0x100 - v) / 2;
            choiceWindowParameters->yPosition = three + 0x18;
            choiceWindowParameters->yPosition = choiceWindowParameters->yPosition + 1;
            choiceWindowParameters->b1a = 6;
            choiceWindowParameters->b1b = z;
            choiceWindowParameters->f48 |= 0xc;
            return window->messageIndexCount;
        }
        case 2: {
            UiMessageIndexTextWindowParameters *detailTextParameters = (UiMessageIndexTextWindowParameters *)message->f8;
            MI_CpuFill8(detailTextParameters, 0, 0x24);
            detailTextParameters->f0 = 1;
            detailTextParameters->f4 = 0;
            detailTextParameters->f8 = 0;
            detailTextParameters->fc = 0;
            detailTextParameters->f18 = 0;
            detailTextParameters->f1c = 1;
            detailTextParameters->f20 |= 8;
            detailTextParameters->xPosition = 0x7fff;
            detailTextParameters->yPosition = 0x7fff;
            detailTextParameters->f8 = 1;
            detailTextParameters->f4 = 2;
            detailTextParameters->f0 = 0;
            detailTextParameters->b14 = UiWindow_CalculateConsecutiveMessageWidth(0xa7f8, 0x41);
            if (detailTextParameters->b14 < 0xfc) detailTextParameters->b14 = 0xfc;
            detailTextParameters->b15 = 0x38;
            detailTextParameters->yPosition = -4;
            detailTextParameters->f20 |= 2;
            return window->messageIndexStorage[0] + 0xa7f8;
        }
        }
        break;
    case 0xe: {
        s32 *choiceRowResult = (s32 *)message->f8;
        u32 i;
        *(u16 *)choiceRowResult = window->messageIndexStorage[message->f4] + 0x3a98;
        if (((B2 *)&window->fc8)->applyGroupRestrictions != 0) {
            if (MenuWidget_HasMessageIndexSelectionRestriction(window->messageIndexStorage[message->f4]) != 0) {
                choiceRowResult[1] = 1;
            }
        }
        i = 0;
        goto c1;
    b1:
        if (gUiWindowMessageIndexSelectionRestrictedIndicesStorage[i] == window->messageIndexStorage[message->f4]) goto e1;
        i++;
    c1:
        if (i < 3) goto b1;
    e1:
        if (i >= 3) break;
        i = 0;
        goto c2;
    b2:
        if (gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage[i] == EventScript_GetSceneResourceEntryId()) choiceRowResult[1] = 1;
        i++;
    c2:
        if (i < 1) goto b2;
        break;
    }
    case 0xf:
        return window->messageIndexStorage[message->f4] + 0xa7f8;
    case 0x10:
        if (window->confirmationRequest != 0) {
            if (window->selectedMessageIndex == 0) break;
            if (message->f4 == 0) {
                SaveData_SetByteVariable((s32)abs_00000171, window->selectedMessageIndex);
                SaveData_SetSelectedMessageIndex(window->selectedMessageIndex);
                MenuWidget_SetEntryResultBonusSelector(window->selectedMessageIndex);
                Sound_PlayMenuExtEffect(0x13);
                if (MenuGraphics_PollLowerSubDisplayTextTransition() == 0) {
                    MenuGraphics_StartLowerSubDisplayTextTransition(window->selectedMessageIndex + 0x3a98);
                }
                UiWindow_AdvanceChildSequenceWaitCommand();
            } else {
                window->selectedMessageIndex = 0;
            }
        } else {
            s32 showSelectionConfirmation = 1;
            if (message->f8 & 1) {
                showSelectionConfirmation = 0;
                window->selectedMessageIndex = showSelectionConfirmation;
            } else {
                window->selectedMessageIndex = window->messageIndexStorage[message->f4];
            }
            UiWindow_OpenMessageIndexSelectionPrompt(window, window->selectedMessageIndex, showSelectionConfirmation);
            window->flowState = 2;
            return 0;
        }
        break;
    case 0x11:
        if (window->confirmationRequest != 0) {
            window->selectedMessageIndex = 0;
            break;
        }
        return 0;
    case 2:
        gUiWindows.f38 = 0;
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
