#include "event_message_task.h"
#include "event_script_task.h"
#include "types.h"
typedef struct { u32 facingCode; u16 h4; u16 p6; u32 showsFace; u32 fc; u32 x[2]; } SideSlidingWindowParams;
extern s32 MsgGroup_GetLoadState(u32 groupNumber);
extern void Msg_LoadGroup(s32 heapId, u32 groupNumber, s32 fromFront);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Msg_CopyRecord(u32 messageId, void *recordOut);
extern u32 Obj_CreateSideSlidingMessageWindow(void *inputWindowParams, void *inputMessageRecord);
extern s32 Obj_GetStateById(u32 windowId);
extern void MsgGroup_Unload(u32 groupNumber);
extern void EventScript_ReleaseChoiceFaceTexture(void);
void EventMessage_UpdateGroup40UnitMessageTask(TaskRecord *task)
{
    EventMessageUnitTaskContext *context = task->context;
    SideSlidingWindowParams windowParams;
    u32 messageRecord[4];
    s32 windowState;
    if (context == 0) return;
    switch (context->state) {
    case 0:
        if (MsgGroup_GetLoadState(context->messageGroupNumber) == 0) {
            Msg_LoadGroup(8, context->messageGroupNumber, 1);
            context->groupLoadedByTask = 1;
        }
        context->state = 1;
        return;
    case 1:
        if (MsgGroup_GetLoadState(context->messageGroupNumber) != 2) return;
        MI_CpuFill8(&windowParams, 0, 0x18);
        windowParams.fc = 0;
        MI_CpuFill8(messageRecord, 0, 0x10);
        windowParams.facingCode = context->facingCode;
        windowParams.showsFace = context->showsFace != 0;
        if (windowParams.facingCode <= 1) windowParams.h4 = 0x12;
        Msg_CopyRecord(context->messageId, messageRecord);
        *(u32 *)((u8 *)context + 8) = Obj_CreateSideSlidingMessageWindow(&windowParams, messageRecord);
        context->state = 2;
        return;
    case 2:
        windowState = Obj_GetStateById(*(u32 *)((u8 *)context + 8));
        switch (windowState) {
        case 6:
            if (context->groupLoadedByTask != 0) MsgGroup_Unload(context->messageGroupNumber);
            context->state = 3;
            break;
        case 7:
            break;
        }
        return;
    case 3:
        EventScript_ReleaseChoiceFaceTexture();
        EventScript_FinalizeTaskContext(task);
        Task_Kill(task);
        gEventMessageTaskState.unitMessageTask = 0;
        break;
    }
}
