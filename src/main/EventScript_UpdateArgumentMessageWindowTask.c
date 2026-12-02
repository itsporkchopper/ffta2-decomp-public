#include "types.h"
#pragma opt_propagation off
typedef struct {
    u32 sizeMode, verticalAnchorMode, transitionMode, frameStyle;
    s16 xPlacementOperand, yPlacementOperand;
    u8 widthOperandPixels, heightPixels, f16, f17;
    u32 titleSelector, revealDelayMode;
    u32 openSoundSuppressed : 1; u32 closeSoundSuppressed : 1; u32 b2 : 1; u32 textAdvanceInputSuppressed : 1; u32 choiceCancellationDisabled : 1; u32 pageAdvanceEnabled : 1;
} EventArgumentMessageWindowParameters;
#include "event_script_task.h"
extern void Text_SetPrimaryArgument(u32 argument);
extern void Text_SetSecondaryArgument(u32 argument);
extern u32 EventScript_GetResult();
extern s32 Text_LoadInlineItemIcon(u32 itemId, u32 iconSlotIndex);
extern void Text_ReleaseInlineItemIconResources(u32 iconSlotIndex);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 EventScript_GetMessageData(void);
extern u32 EventScript_GetSecondaryResourceSection(void);
extern void EventMessage_ReadRecord(u32 messageData, u32 unused, u32 messageIndex, void *recordOut);
extern void Msg_CopyRecord(u32 messageId, void *recordOut);
extern u32 Obj_CreateMessageWindow(void *windowParameters, void *messageRecord);
extern void Obj_RequestOpenById(s32);
extern s32 Obj_GetStateById(u32 windowId);
extern void Obj_DestroyById(void *windowIdAddress);
void EventScript_UpdateArgumentMessageWindowTask(TaskRecord *task)
{
    EventScriptTaskContext *messageContext = task->context;
    if (messageContext == 0) return;
    switch (messageContext->state) {
    case 0:
        if (messageContext->argumentMessageWindow.argumentMessageMode == 0 || messageContext->argumentMessageWindow.argumentMessageMode == 1 || messageContext->argumentMessageWindow.argumentMessageMode == 0x400) {
            if (messageContext->argumentMessageWindow.primaryArgument == 0xffff) messageContext->argumentMessageWindow.primaryArgument = EventScript_GetResult();
            messageContext->state = 3;
            break;
        }
        messageContext->state = 1;
        break;
    case 3:
        if (Text_LoadInlineItemIcon(messageContext->argumentMessageWindow.primaryArgument, 0) != 0) messageContext->state = 1;
        break;
    case 1: {
        EventArgumentMessageWindowParameters windowParameters;
        u32 messageRecordWords[4];
        u32 one;
        u32 messageSelector = 0x909b;
        u16 argumentMessageMode;
        argumentMessageMode = messageContext->argumentMessageWindow.argumentMessageMode;
        switch (argumentMessageMode) {
        case 0:
            Text_SetPrimaryArgument(messageContext->argumentMessageWindow.primaryArgument);
            Text_SetSecondaryArgument(messageContext->argumentMessageWindow.secondaryArgument);
            if (messageContext->argumentMessageWindow.secondaryArgument != 1) messageSelector += 1;
            break;
        case 1:
            Text_SetPrimaryArgument(messageContext->argumentMessageWindow.primaryArgument);
            Text_SetSecondaryArgument(messageContext->argumentMessageWindow.secondaryArgument);
            if (messageContext->argumentMessageWindow.secondaryArgument == 1) messageSelector += 2; else messageSelector += 3;
            break;
        case 2:
            Text_SetPrimaryArgument(messageContext->argumentMessageWindow.primaryArgument);
            messageSelector += 5;
            break;
        case 3:
            Text_SetPrimaryArgument(messageContext->argumentMessageWindow.primaryArgument);
            messageSelector += 6;
            break;
        case 4:
            Text_SetPrimaryArgument(messageContext->argumentMessageWindow.primaryArgument);
            messageSelector += 4;
            break;
        case 0x400:
            Text_SetPrimaryArgument(messageContext->argumentMessageWindow.primaryArgument);
            Text_SetSecondaryArgument(messageContext->argumentMessageWindow.secondaryArgument);
            messageSelector = messageContext->argumentMessageWindow.customEventMessageIndex;
            break;
        }
        if (messageContext->argumentMessageWindow.argumentMessageMode == 0x400) {
            EventMessage_ReadRecord(EventScript_GetMessageData(), EventScript_GetSecondaryResourceSection(), messageSelector, messageRecordWords);
        } else {
            Msg_CopyRecord(messageSelector, messageRecordWords);
        }
        MI_CpuFill8(&windowParameters, 0, 0x24);
        one = 1;
        windowParameters.textAdvanceInputSuppressed = 1;
        windowParameters.titleSelector = 0;
        windowParameters.revealDelayMode = one;
        windowParameters.xPlacementOperand = 0x7fff;
        windowParameters.sizeMode = one;
        windowParameters.verticalAnchorMode = 0;
        windowParameters.transitionMode = one;
        windowParameters.frameStyle = 0;
        windowParameters.yPlacementOperand = 0x40;
        windowParameters.textAdvanceInputSuppressed = 0;
        windowParameters.pageAdvanceEnabled = 1;
        { u32 windowId = Obj_CreateMessageWindow(&windowParameters, messageRecordWords);
        messageContext->windowId = windowId;
        Obj_RequestOpenById(windowId); }
        messageContext->state = 2;
        break;
    }
    case 2:
        switch (Obj_GetStateById(messageContext->windowId)) {
        case 5: Obj_DestroyById(&messageContext->windowId); break;
        case 6: messageContext->state = 4; break;
        }
        break;
    case 4:
        Text_ReleaseInlineItemIconResources(0);
        EventScript_FinalizeTaskContext(task);
        break;
    }
}
