#include "pad.h"
#include "ui_sequence_request.h"

typedef struct UiSequenceCommand { u8 commandType; u8 pad[3]; u32 operand; } UiSequenceCommand;
typedef struct UiSequenceObjectPrefix {
    u8 pad0[0x78];
    u32 objectFlags;
    u8 pad7c[0x88 - 0x7c];
    u32 requestSlots[5];
    UiSequenceCommand *commands;
    u8 commandCount;
    u8 fa1;
    u8 currentCommandIndex;
    u8 requestLifecycleState;
    s32 commandElapsedSteps;
    u32 b0 : 1;
    s32 advanceRequested : 1;
    u32 b2 : 1;
    s32 commandInitialized : 1;
    u32 rest : 28;
} UiSequenceObjectPrefix;

typedef struct UiSequenceCreateRequestCommand {
    u8 requestSlotIndex; u8 pad1[3];
    UiSequenceRequestConstructor createRequestCallback;
    u32 inlineCreationParameterWord;
    s16 drawPriorityOffset; s16 pade;
    u32 requestCreationData;
} UiSequenceCreateRequestCommand;
typedef struct UiSequenceDisplayTransitionCommand { u8 transitionSelector; u8 pad1; u16 transitionArgument; } UiSequenceDisplayTransitionCommand;
typedef struct UiSequenceSoundFadeCommand { u32 soundPlayer; u16 targetVolumePercent; u16 fadeStepCount; } UiSequenceSoundFadeCommand;

extern u32 UiSequence_StepPositionAndOpacity(UiSequenceObjectPrefix *sequenceObject, u32 positionOpacityParameters);
extern u32 UiSequence_StepOpacityFadeIn(UiSequenceObjectPrefix *o, u32 n);
extern u32 UiSequence_StepOpacityFadeOut(UiSequenceObjectPrefix *o, u32 n);

extern u32 Touch_GetFlags();
extern u32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern void UiObj_HideTree(UiSequenceObjectPrefix *treeCursor);
extern void UiObj_RequestDestroy(UiSequenceObjectPrefix *object);
extern void UiObj_SetDrawPriority(u32 object, s32 drawPriority);
extern void UiSequence_RequestAdvance(u32 requestAddress);
extern BOOL UiWindow_IsRequestComplete(u32 requestAddress);
extern void UiWindow_DestroyRequest(u32 requestAddress);
extern u32 UiWindow_QueryRequestLifecycleCode(u32 requestWindow);
extern u32 MenuGraphics_GetSubDisplayMessageTransitionState();
extern u32 MenuGraphics_StartSubDisplayMessageTransition(u32 messageId);
extern u32 MenuGraphics_GetUpperSubDisplayTextTransitionState();
extern void MenuGraphics_StartUpperSubDisplayTextTransition(u32 v);
extern u32 MenuGraphics_PollLowerSubDisplayTextTransition();
extern void MenuGraphics_StartLowerSubDisplayTextTransition(u32 messageId);
extern void UiWindow_SetResourceRequestPaused(u32 resourceRequestDisplay, u32 paused);
extern void UiWindow_SetResourceRequestLoopRange(u32 requestWindow, void *loopRange);
extern void SndPlayer_Start(void *player, u32 sequenceId);
extern void SndPlayer_FadeVolume(u32 player, u32 fadeStepCount, u32 volumePercent);
extern const u32 gUiSequenceCommonSoundBankMasks[];
extern u32 Sound_HasCommonBank(u32 bankMask);
extern void Sound_PlayMenuEffect(u32 effectId);
extern void Sound_PlayBattleEffect(u32 soundId);
extern void Sound_PlayMenuExtEffect(u32 effectId);
extern void Sound_PlayMenuHenseiEffect(u32 effectId);
extern void Graphics_RequestScreenFade(u32 fadeFlags, u32 defaultScreenSelection, s32 fadeDuration, u32 unusedParameter);

u32 UiSequence_ProcessCommands(UiSequenceObjectPrefix *sequenceObject)
{
    UiSequenceCommand *command;
    u32 commandComplete;
    u32 commandIndex;
    u32 commandCount;
    u32 commandType;
    u8 touchCoordinatesYX[2];
    commandComplete = 0;
    if (sequenceObject->commands == 0) return 1;
    commandCount = sequenceObject->commandCount;
    if (commandCount == 0) return 1;
    commandIndex = sequenceObject->currentCommandIndex;
    if (commandIndex == commandCount) return 1;
top:
    command = &sequenceObject->commands[commandIndex];
    commandType = command->commandType;
    switch (commandType) {
    case 1: {
        u32 positionOpacityParameters = command->operand;
        if (sequenceObject->commandInitialized == 0) {
            sequenceObject->commandElapsedSteps = 0;
            sequenceObject->commandInitialized = 1;
        }
        commandComplete = UiSequence_StepPositionAndOpacity(sequenceObject, positionOpacityParameters);
        break;
    }
    case 2:
        if (sequenceObject->commandInitialized == 0) {
            sequenceObject->commandElapsedSteps = 0;
            sequenceObject->commandInitialized = 1;
        }
        commandComplete = UiSequence_StepOpacityFadeIn(sequenceObject, command->operand);
        break;
    case 3:
        if (sequenceObject->commandInitialized == 0) {
            sequenceObject->commandElapsedSteps = 0;
            sequenceObject->commandInitialized = 1;
        }
        commandComplete = UiSequence_StepOpacityFadeOut(sequenceObject, command->operand);
        break;
    case 5:
        if (sequenceObject->commandInitialized == 0) {
            sequenceObject->commandElapsedSteps = 0;
            sequenceObject->commandInitialized = 1;
        }
        if (sequenceObject->commandElapsedSteps >= (s32)command->operand) {
            commandComplete = 1;
        } else {
            sequenceObject->commandElapsedSteps = sequenceObject->commandElapsedSteps + 1;
        }
        break;
    case 6: {
        u32 t = Pad_GetPressed();
        if (command->operand & t) commandComplete = 1;
        t = Touch_GetFlags();
        if (t & 2) commandComplete = 1;
        break;
    }
    case 7: {
        u32 waitInputOperand = command->operand;
        u32 waitButtonMask = (u16)waitInputOperand;
        u16 inputWaitLimit = (s32)waitInputOperand >> 16;
        u32 effectiveButtons = Pad_GetPressed();
        u32 touchFlags = Touch_GetFlags();
        if (sequenceObject->commandInitialized == 0) {
            sequenceObject->commandElapsedSteps = 0;
            sequenceObject->commandInitialized = 1;
        }
        if ((u32)sequenceObject->commandElapsedSteps >= inputWaitLimit) {
            commandComplete = 1;
            break;
        }
        sequenceObject->commandElapsedSteps = sequenceObject->commandElapsedSteps + 1;
        if (touchFlags & 2) {
            if (Touch_GetPos(&touchCoordinatesYX[1], &touchCoordinatesYX[0]) != 0) effectiveButtons = (u16)waitButtonMask;
        }
        if (effectiveButtons & waitButtonMask) commandComplete = 1;
        break;
    }
    case 8:
        if (sequenceObject->advanceRequested != 0) commandComplete = 1;
        break;
    case 9:
        UiObj_HideTree(sequenceObject);
        if (sequenceObject != 0) sequenceObject->objectFlags |= 0x80;
        commandComplete = 1;
        sequenceObject->requestLifecycleState = 0x80;
        break;
    case 10:
        UiObj_RequestDestroy(sequenceObject);
        if (sequenceObject != 0) sequenceObject->objectFlags |= 0x80;
        commandComplete = 1;
        sequenceObject->requestLifecycleState = 0x80;
        break;
    case 11: {
        UiSequenceCreateRequestCommand *createRequestCommand = (UiSequenceCreateRequestCommand *)command->operand;
        if (createRequestCommand != 0 && sequenceObject->requestSlots[createRequestCommand->requestSlotIndex] == 0) {
            UiSequenceCreationArguments creationArguments;
            creationArguments.inlineCreationParameters = (u32)createRequestCommand + 8;
            creationArguments.requestCreationData = createRequestCommand->requestCreationData;
            creationArguments.sequenceOwner = sequenceObject;
            sequenceObject->requestSlots[createRequestCommand->requestSlotIndex] = createRequestCommand->createRequestCallback(&creationArguments);
            if (sequenceObject->requestSlots[createRequestCommand->requestSlotIndex] != 0 && createRequestCommand->drawPriorityOffset != 0)
                UiObj_SetDrawPriority(sequenceObject->requestSlots[createRequestCommand->requestSlotIndex], (s16)(createRequestCommand->drawPriorityOffset + 100));
        }
        commandComplete = 1;
        break;
    }
    case 12:
        if (sequenceObject->requestSlots[command->operand] != 0) UiSequence_RequestAdvance(sequenceObject->requestSlots[command->operand]);
        commandComplete = 1;
        break;
    case 13:
        if (sequenceObject->requestSlots[command->operand] != 0) {
            if (UiWindow_IsRequestComplete(sequenceObject->requestSlots[command->operand]) == 0) break;
            UiWindow_DestroyRequest(sequenceObject->requestSlots[command->operand]);
            commandComplete = 1;
            sequenceObject->requestSlots[command->operand] = 0;
        } else {
            commandComplete = 1;
        }
        break;
    case 14: {
        u32 lifecycleWaitOperand = command->operand;
        u16 requiredLifecycleCode = (s32)lifecycleWaitOperand >> 16;
        if (sequenceObject->requestSlots[(u16)lifecycleWaitOperand] != 0) {
            if (requiredLifecycleCode == UiWindow_QueryRequestLifecycleCode(sequenceObject->requestSlots[(u16)lifecycleWaitOperand])) commandComplete = 1;
        } else {
            commandComplete = 1;
        }
        break;
    }
    case 15: {
        UiSequenceDisplayTransitionCommand *displayTransitionCommand = (UiSequenceDisplayTransitionCommand *)command->operand;
        switch (displayTransitionCommand->transitionSelector) {
        case 0:
            if (MenuGraphics_GetSubDisplayMessageTransitionState() == 0) MenuGraphics_StartSubDisplayMessageTransition(0);
            break;
        case 1:
            if (MenuGraphics_GetUpperSubDisplayTextTransitionState() == 0) MenuGraphics_StartUpperSubDisplayTextTransition(displayTransitionCommand->transitionArgument);
            break;
        case 2:
            if (MenuGraphics_PollLowerSubDisplayTextTransition() == 0) MenuGraphics_StartLowerSubDisplayTextTransition(displayTransitionCommand->transitionArgument);
            break;
        }
        commandComplete = 1;
        break;
    }
    case 16:
        switch (command->operand) {
        case 0:
            if (MenuGraphics_GetSubDisplayMessageTransitionState() == 2) commandComplete = 1;
            break;
        case 1:
            if (MenuGraphics_GetUpperSubDisplayTextTransitionState() == 2) commandComplete = 1;
            break;
        case 2:
            if (MenuGraphics_PollLowerSubDisplayTextTransition() == 2) commandComplete = 1;
            break;
        default:
            commandComplete = 1;
            break;
        }
        break;
    case 17:
    case 18:
        if (sequenceObject->requestSlots[command->operand] != 0) UiWindow_SetResourceRequestPaused(sequenceObject->requestSlots[command->operand], commandType == 0x11);
        commandComplete = 1;
        break;
    case 19: {
        u32 *loopRangeCommandWords = (u32 *)command->operand;
        if (loopRangeCommandWords != 0) {
            if (sequenceObject->requestSlots[loopRangeCommandWords[0]] != 0) UiWindow_SetResourceRequestLoopRange(sequenceObject->requestSlots[loopRangeCommandWords[0]], loopRangeCommandWords + 1);
        }
        commandComplete = 1;
        break;
    }
    case 20:
        if (sequenceObject->requestSlots[command->operand] != 0) UiWindow_SetResourceRequestLoopRange(sequenceObject->requestSlots[command->operand], 0);
        commandComplete = 1;
        break;
    case 21:
        if (command->operand != 0) SndPlayer_Start((void *)command->operand, 0);
        commandComplete = 1;
        break;
    case 22: {
        u32 soundEffectOperand = command->operand;
        u16 soundEffectId = soundEffectOperand;
        u16 soundBankIndex = (s32)soundEffectOperand >> 16;
        commandComplete = 1;
        if (Sound_HasCommonBank(gUiSequenceCommonSoundBankMasks[soundBankIndex]) != 0) {
            switch (soundBankIndex) {
            case 0: Sound_PlayMenuEffect(soundEffectId); break;
            case 1: Sound_PlayBattleEffect(soundEffectId); break;
            case 2: Sound_PlayMenuExtEffect(soundEffectId); break;
            case 3: Sound_PlayMenuHenseiEffect(soundEffectId); break;
            }
        }
        break;
    }
    case 23: {
        UiSequenceSoundFadeCommand *soundFadeCommand = (UiSequenceSoundFadeCommand *)command->operand;
        if (soundFadeCommand != 0) SndPlayer_FadeVolume(soundFadeCommand->soundPlayer, soundFadeCommand->fadeStepCount, soundFadeCommand->targetVolumePercent);
        commandComplete = 1;
        break;
    }
    case 24: {
        s32 screenFadeOperand = command->operand;
        u32 fadeDurationBits = (u16)(screenFadeOperand >> 16);
        u32 fadeDuration = (u16)fadeDurationBits;
        Graphics_RequestScreenFade(screenFadeOperand & 0xff, (screenFadeOperand >> 8) & 0xff, (s16)fadeDuration, 0);
        commandComplete = 1;
        break;
    }
    default:
        break;
    }
    if (commandComplete != 0) {
        sequenceObject->currentCommandIndex = sequenceObject->currentCommandIndex + 1;
        commandComplete = 0;
        sequenceObject->commandInitialized = 0;
        commandIndex = sequenceObject->currentCommandIndex;
        commandCount = sequenceObject->commandCount;
        if (commandIndex != commandCount) goto top;
        return 1;
    }
    return 0;
}

const u32 gUiSequenceCommonSoundBankMasks[4] = { 1, 2, 4, 8 };
