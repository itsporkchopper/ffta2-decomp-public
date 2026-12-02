#include "event_script_task.h"
#include "types.h"
typedef struct { u32 placementMode; u16 verticalOffset; u16 f6; u32 faceTextureEnabled; u32 revealDelayMode; u32 f10; u32 textAdvanceInputSuppressed : 1; } SideSlidingMessageWindowParameters;
typedef struct { u8 pad[8]; u32 windowId; u8 pad2[1]; u8 state; u8 pad3[4]; u8 placementMode; u8 faceTextureEnabled; u8 textAdvanceInputSuppressed; } EventChoiceWindowStatePrefixView;
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void EventScript_SetLastWindowChoiceIndex(u32 choiceIndex);
extern u32 EventScript_GetMessageData(void);
extern u32 EventScript_GetSecondaryResourceSection(void);
extern void EventMessage_ReadRecord(u32 table, u32 unused, u32 recordIndex, void *recordOut);
extern u32 Obj_CreateSideSlidingMessageWindow(void *inputWindowParams, void *inputMessageRecord);
extern s32 Obj_GetStateById(u32 windowId);
extern u32 Obj_GetChoiceIndexById(s32 windowId);
extern void EventScript_ReleaseChoiceFaceTexture(void);
void EventScript_UpdateChoiceWindowTask(TaskRecord *task)
{
    EventChoiceWindowStatePrefixView *choiceWindowContext = task->context;
    if (choiceWindowContext == 0) return;
    switch (choiceWindowContext->state) {
    case 0: {
        SideSlidingMessageWindowParameters windowParams;
        u32 messageRecord[4];
        u32 messageData;
        MI_CpuFill8(&windowParams, 0, 0x18);
        windowParams.revealDelayMode = 0;
        MI_CpuFill8(messageRecord, 0, 0x10);
        windowParams.placementMode = choiceWindowContext->placementMode;
        windowParams.faceTextureEnabled = choiceWindowContext->faceTextureEnabled != 0;
        if (choiceWindowContext->textAdvanceInputSuppressed != 0) windowParams.textAdvanceInputSuppressed = 1;
        if (windowParams.placementMode <= 1) windowParams.verticalOffset = 0x12;
        EventScript_SetLastWindowChoiceIndex(0);
        messageData = EventScript_GetMessageData();
        EventMessage_ReadRecord(messageData, EventScript_GetSecondaryResourceSection(), *(u16 *)((u8 *)choiceWindowContext + 0x10), messageRecord);
        choiceWindowContext->windowId = Obj_CreateSideSlidingMessageWindow(&windowParams, messageRecord);
        choiceWindowContext->state = 2;
        break;
    }
    case 2:
        switch (Obj_GetStateById(choiceWindowContext->windowId)) {
        case 6: choiceWindowContext->state = 4; break;
        case 7:
            EventScript_SetLastWindowChoiceIndex(
                Obj_GetChoiceIndexById((s32)choiceWindowContext->windowId));
            break;
        }
        break;
    case 4:
        EventScript_ReleaseChoiceFaceTexture();
        EventScript_FinalizeTaskContext(task);
        break;
    }
}
