#include "types.h"
typedef struct {
    u32 sizeMode, verticalAnchorMode, transitionMode, frameStyle;
    s16 xPlacementOperand, yPlacementOperand;
    u8 widthOperandPixels, heightPixels, f16, f17;
    u32 titleSelector, revealDelayMode;
    u32 openSoundSuppressed : 1; u32 closeSoundSuppressed : 1; u32 b2 : 1; u32 textAdvanceInputSuppressed : 1; u32 choiceCancellationDisabled : 1; u32 b5 : 1;
} EventScriptMessageWindowParameters;
typedef struct { u32 pad; u32 pad2; u32 windowId; u8 pad3[1]; u8 taskState; u8 pad4[2]; u16 messageIndex; u8 f12, titleSelectorCode, yPlacementOffset, f15, scaleTransitionEnabled, f17, textAdvanceInputSuppressed, titleTextureLoadIssued, choiceCancellationDisabled; } EventScriptMessageWindowStateView;
typedef struct { u32 pad; u32 pad2; EventScriptMessageWindowStateView *taskContext; } EventScriptMessageWindowTaskPrefixView;
extern const char gEventScriptMessageWindowTitleLookupNameStorage[], gEventScriptMessageWindowTitleLoadNameStorage[], gEventScriptMessageWindowTitlePollNameStorage[], gEventScriptMessageWindowTitleReleaseNameStorage[];
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern s32 UiTexture_FindByName(const char *textureName);
extern void UiTexture_GetOrLoad(u32 completionContext, const char *textureName, u32 graphicsHeapSelector, u32 pixelAllocationBytes);
extern s32 UiTexture_IsLoadRequestInactive();
extern void UiTexture_Release();
extern void EventScript_SetLastWindowChoiceIndex();
extern u32 EventScript_GetMessageData(void);
extern u32 EventScript_GetSecondaryResourceSection(void);
extern void EventMessage_ReadRecord(u32 messageData, u32 b, u32 messageIndex, void *messageRecordOut);
extern u32 Obj_CreateMessageWindow(void *windowParameters, void *textInput);
extern void Obj_RequestOpenById();
extern s32 Obj_GetStateById(u32 windowId);
extern void Obj_GetChoiceIndexById(u32 windowId);
extern void Obj_DestroyById(void *windowIdAddress);
extern void EventScript_FinalizeTaskContext(EventScriptMessageWindowTaskPrefixView *task);
void EventScript_UpdateMessageWindowTask(EventScriptMessageWindowTaskPrefixView *task)
{
    EventScriptMessageWindowStateView *messageWindowContext = task->taskContext;
    if (messageWindowContext == 0) return;
    switch (messageWindowContext->taskState) {
    case 0:
        if (messageWindowContext->titleSelectorCode != 0) {
            if (UiTexture_FindByName(gEventScriptMessageWindowTitleLookupNameStorage) == 0) {
                UiTexture_GetOrLoad(0, gEventScriptMessageWindowTitleLoadNameStorage, 2, 0);
                messageWindowContext->titleTextureLoadIssued = 1;
            }
        }
        if (messageWindowContext->titleTextureLoadIssued != 0) messageWindowContext->taskState = 3; else messageWindowContext->taskState = 1;
        break;
    case 3:
        UiTexture_FindByName(gEventScriptMessageWindowTitlePollNameStorage);
        if (UiTexture_IsLoadRequestInactive() != 0) messageWindowContext->taskState = 1;
        break;
    case 1: {
        EventScriptMessageWindowParameters windowParameters;
        u32 messageRecord[4];
        u32 messageData;
        MI_CpuFill8(&windowParameters, 0, 0x24);
        windowParameters.sizeMode = 1; windowParameters.verticalAnchorMode = 0; windowParameters.transitionMode = 0; windowParameters.frameStyle = 0; windowParameters.titleSelector = 0; windowParameters.revealDelayMode = 1;
        windowParameters.textAdvanceInputSuppressed = 1;
        windowParameters.xPlacementOperand = 0x7fff; windowParameters.yPlacementOperand = 0x7fff;
        MI_CpuFill8(messageRecord, 0, 0x10);
        EventScript_SetLastWindowChoiceIndex(0);
        windowParameters.textAdvanceInputSuppressed = 0; windowParameters.b5 = 1;
        if (messageWindowContext->f15 != 0) {
            windowParameters.sizeMode = 1; windowParameters.frameStyle = 0;
            if (messageWindowContext->titleSelectorCode != 0) windowParameters.titleSelector = messageWindowContext->titleSelectorCode + 1;
        } else {
            windowParameters.sizeMode = 2; windowParameters.frameStyle = 1; windowParameters.heightPixels = 0x38; windowParameters.revealDelayMode = 0; windowParameters.openSoundSuppressed = 1; windowParameters.closeSoundSuppressed = 1;
        }
        if (messageWindowContext->textAdvanceInputSuppressed != 0) windowParameters.textAdvanceInputSuppressed = 1;
        if (messageWindowContext->choiceCancellationDisabled != 0) windowParameters.choiceCancellationDisabled = 1;
        windowParameters.b2 = messageWindowContext->f17;
        if (messageWindowContext->scaleTransitionEnabled != 0) windowParameters.transitionMode = 1; else windowParameters.transitionMode = 0;
        windowParameters.yPlacementOperand = (s8)messageWindowContext->yPlacementOffset + 0x10;
        messageData = EventScript_GetMessageData();
        EventMessage_ReadRecord(messageData, EventScript_GetSecondaryResourceSection(), messageWindowContext->messageIndex, messageRecord);
        messageWindowContext->windowId = Obj_CreateMessageWindow(&windowParameters, messageRecord);
        Obj_RequestOpenById();
        messageWindowContext->taskState = 2;
        break;
    }
    case 2:
        switch (Obj_GetStateById(messageWindowContext->windowId)) {
        case 5:
            Obj_GetChoiceIndexById(messageWindowContext->windowId);
            EventScript_SetLastWindowChoiceIndex();
            Obj_DestroyById(&messageWindowContext->windowId);
            break;
        case 6: messageWindowContext->taskState = 4; break;
        }
        break;
    case 4:
        if (messageWindowContext->titleTextureLoadIssued != 0) {
            UiTexture_FindByName(gEventScriptMessageWindowTitleReleaseNameStorage);
            UiTexture_Release();
        }
        EventScript_FinalizeTaskContext(task);
        break;
    }
}
