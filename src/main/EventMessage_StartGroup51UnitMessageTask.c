#include "event_message_task.h"
#include "event_script_task.h"
#include "types.h"
extern void EventMessage_UpdateGroup51UnitMessageTask(TaskRecord *task);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 Unit_GetDataProperty(u32 unit, u32 k);
extern s32 Unit_GetDirection(u32 unit);
extern u32 Unit_GetFaceTextureId(u32 unitAddress);
extern void EventScript_EnsureChoiceFaceTexture(u32 faceTextureId, u32 flipX);
static inline BOOL zero6(u32 unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL nz4(u32 unit) {
    return Unit_GetProperty(unit, 4) != 0;
}
#pragma opt_lifetimes off
void EventMessage_StartGroup51UnitMessageTask(u32 unit, u32 unused, s32 flag)
{
    TaskRecord *task;
    EventMessageUnitTaskContext *context;
    u32 flipFace;
    u32 faceTextureId;
    u16 messageId;
    if (gEventMessageTaskState.unitMessageTask != 0) return;
    task = EventScript_CreateTask(sizeof(EventMessageUnitTaskContext), EventMessage_UpdateGroup51UnitMessageTask, 0x84, 0);
    gEventMessageTaskState.unitMessageTask = task;
    context = task->context;
    context->state = 0;
    context->unit = unit;
    context->messageGroupNumber = 0x33;
    context->showsFace = 1;
    context->facingCode = 1;
    if (!zero6(unit)) {
        switch (Unit_GetDirection(unit)) {
        case 0: context->facingCode = 1; break;
        case 2: context->facingCode = 0; break;
        case 3: context->facingCode = 2; break;
        case 1: context->facingCode = 3; break;
        default: context->facingCode = 1; break;
        }
    }
    if (context->showsFace != 0) {
        if (Unit_GetDataProperty(unit, 0x4f) == 0) context->showsFace = 0;
    }
    if (context->showsFace != 0) {
        flipFace = (context->facingCode & 1) != 0;
        faceTextureId = Unit_GetFaceTextureId(unit);
        EventScript_EnsureChoiceFaceTexture(faceTextureId, flipFace);
    }
    messageId = Unit_GetDataProperty(unit, 0xb5);
    if (!nz4(unit)) {
        messageId = messageId / 3;
        messageId = messageId * 2;
        if (flag == 0) messageId = messageId + 1;
        messageId = messageId + 0xc739;
    } else {
        messageId = messageId - 0x16;
        messageId = messageId * 2;
        if (flag == 0) messageId = messageId + 1;
        messageId = messageId + 0xc747;
    }
    context->messageId = messageId;
}
