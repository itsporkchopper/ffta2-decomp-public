#include "types.h"
#include "ui_texture_cache.h"
typedef struct {
    u32 sizeMode, verticalAnchorMode, transitionMode, frameStyle;
    s16 xPlacementOperand, yPlacementOperand;
    u8 widthOperandPixels, heightPixels, f16, f17;
    u32 titleSelector, revealDelayMode;
    u32 openSoundSuppressed : 1; u32 closeSoundSuppressed : 1; u32 textCentered : 1; u32 textAdvanceInputSuppressed : 1; u32 choiceCancellationDisabled : 1; u32 pageAdvanceEnabled : 1;
} EventScriptMessageWindowParameters;
#include "event_script_task.h"
extern const char gEventScriptMessageWindowTitleLookupNameStorage[], gEventScriptMessageWindowTitleLoadNameStorage[], gEventScriptMessageWindowTitlePollNameStorage[], gEventScriptMessageWindowTitleReleaseNameStorage[];
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern UiTextureCacheEntry *UiTexture_FindByName(s32 nameAddress);
extern void UiTexture_GetOrLoad(u32 completionContext, const char *textureName, u32 graphicsHeapSelector, u32 pixelAllocationBytes);
extern s32 UiTexture_IsLoadRequestInactive(s32 textureAddress);
extern void UiTexture_Release(UiTextureCacheEntry *texture);
extern void EventScript_SetLastWindowChoiceIndex(u32 choiceIndex);
extern u32 EventScript_GetMessageData(void);
extern u32 EventScript_GetSecondaryResourceSection(void);
extern void EventMessage_ReadRecord(u32 messageData, u32 unused, u32 messageIndex, void *messageRecordOut);
extern u32 Obj_CreateMessageWindow(void *windowParameters, void *textInput);
extern void Obj_RequestOpenById(s32 windowId);
extern s32 Obj_GetStateById(u32 windowId);
extern u32 Obj_GetChoiceIndexById(s32 windowId);
extern void Obj_DestroyById(void *windowIdAddress);
void EventScript_UpdateMessageWindowTask(TaskRecord *task)
{
    EventScriptTaskContext *messageWindowContext = task->context;
    if (messageWindowContext == 0) return;
    switch (messageWindowContext->state) {
    case 0:
        if (messageWindowContext->messageWindow.titleSelectorCode != 0) {
            if (UiTexture_FindByName((s32)gEventScriptMessageWindowTitleLookupNameStorage) == 0) {
                UiTexture_GetOrLoad(0, gEventScriptMessageWindowTitleLoadNameStorage, 2, 0);
                messageWindowContext->messageWindow.titleTextureLoadIssued = 1;
            }
        }
        if (messageWindowContext->messageWindow.titleTextureLoadIssued != 0) messageWindowContext->state = 3; else messageWindowContext->state = 1;
        break;
    case 3: {
        UiTextureCacheEntry *titleTexture =
            UiTexture_FindByName((s32)gEventScriptMessageWindowTitlePollNameStorage);
        if (UiTexture_IsLoadRequestInactive((s32)titleTexture) != 0) messageWindowContext->state = 1;
        break;
    }
    case 1: {
        EventScriptMessageWindowParameters windowParameters;
        u32 messageRecord[4];
        u32 messageData;
        u32 windowId;
        MI_CpuFill8(&windowParameters, 0, 0x24);
        windowParameters.sizeMode = 1; windowParameters.verticalAnchorMode = 0; windowParameters.transitionMode = 0; windowParameters.frameStyle = 0; windowParameters.titleSelector = 0; windowParameters.revealDelayMode = 1;
        windowParameters.textAdvanceInputSuppressed = 1;
        windowParameters.xPlacementOperand = 0x7fff; windowParameters.yPlacementOperand = 0x7fff;
        MI_CpuFill8(messageRecord, 0, 0x10);
        EventScript_SetLastWindowChoiceIndex(0);
        windowParameters.textAdvanceInputSuppressed = 0; windowParameters.pageAdvanceEnabled = 1;
        if (messageWindowContext->messageWindow.useFramedStyle != 0) {
            windowParameters.sizeMode = 1; windowParameters.frameStyle = 0;
            if (messageWindowContext->messageWindow.titleSelectorCode != 0) windowParameters.titleSelector = messageWindowContext->messageWindow.titleSelectorCode + 1;
        } else {
            windowParameters.sizeMode = 2; windowParameters.frameStyle = 1; windowParameters.heightPixels = 0x38; windowParameters.revealDelayMode = 0; windowParameters.openSoundSuppressed = 1; windowParameters.closeSoundSuppressed = 1;
        }
        if (messageWindowContext->messageWindow.textAdvanceInputSuppressed != 0) windowParameters.textAdvanceInputSuppressed = 1;
        if (messageWindowContext->messageWindow.choiceCancellationDisabled != 0) windowParameters.choiceCancellationDisabled = 1;
        windowParameters.textCentered = messageWindowContext->messageWindow.textCentered;
        if (messageWindowContext->messageWindow.scaleTransitionEnabled != 0) windowParameters.transitionMode = 1; else windowParameters.transitionMode = 0;
        windowParameters.yPlacementOperand = (s8)messageWindowContext->messageWindow.yPlacementOffset + 0x10;
        messageData = EventScript_GetMessageData();
        EventMessage_ReadRecord(messageData, EventScript_GetSecondaryResourceSection(), messageWindowContext->messageWindow.messageIndex, messageRecord);
        windowId = Obj_CreateMessageWindow(&windowParameters, messageRecord);
        messageWindowContext->windowId = windowId;
        Obj_RequestOpenById((s32)windowId);
        messageWindowContext->state = 2;
        break;
    }
    case 2:
        switch (Obj_GetStateById(messageWindowContext->windowId)) {
        case 5:
            EventScript_SetLastWindowChoiceIndex(
                Obj_GetChoiceIndexById((s32)messageWindowContext->windowId));
            Obj_DestroyById(&messageWindowContext->windowId);
            break;
        case 6: messageWindowContext->state = 4; break;
        }
        break;
    case 4:
        if (messageWindowContext->messageWindow.titleTextureLoadIssued != 0) {
            UiTexture_Release(
                UiTexture_FindByName((s32)gEventScriptMessageWindowTitleReleaseNameStorage));
        }
        EventScript_FinalizeTaskContext(task);
        break;
    }
}
