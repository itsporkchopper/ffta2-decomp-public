#include "event_message_task.h"
#include "event_script_task.h"
#include "types.h"
#include "unit.h"
extern void EventMessage_UpdateGroup40UnitMessageTask(TaskRecord *task);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 Unit_GetDataProperty(u32 unit, u32 k);
extern s32 Unit_GetDirection(u32 unit);
extern u32 Unit_GetFaceTextureId(u32 unitAddress);
extern void EventScript_EnsureChoiceFaceTexture(u32 faceTextureId, u32 flipX);
extern u32 Rand_NextU32(s32 a);
static inline BOOL zero6(u32 unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL nz4(u32 unit) {
    return Unit_GetProperty(unit, 4) != 0;
}
void EventMessage_StartGroup40UnitMessageTask(u32 unit)
{
    TaskRecord *task;
    EventMessageUnitTaskContext *context;
    u8 isEnemySide;
    u32 messageVariant;
    u32 flipFace;
    u32 faceTextureId;
    if (gEventMessageTaskState.unitMessageTask != 0) return;
    task = EventScript_CreateTask(sizeof(EventMessageUnitTaskContext), EventMessage_UpdateGroup40UnitMessageTask, 0x84, 0);
    gEventMessageTaskState.unitMessageTask = task;
    context = task->context;
    context->state = 0;
    context->unit = unit;
    context->messageGroupNumber = 0x28;
    context->showsFace = 1;
    context->facingCode = 1;
    isEnemySide = (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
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
        if (Unit_GetDataProperty(unit, isEnemySide ? 0x50 : 0x4f) == 0) context->showsFace = 0;
    }
    if (context->showsFace != 0) {
        flipFace = (context->facingCode & 1) != 0; faceTextureId = Unit_GetFaceTextureId(unit); EventScript_EnsureChoiceFaceTexture(faceTextureId, flipFace);
    }
    context->messageId = 0x9c40;
    messageVariant = Unit_GetDataProperty(unit, 0xb5) & 0xff;
    if (!nz4(unit)) {
        u32 randomValue = Rand_NextU32(0);
        messageVariant = (messageVariant + (u8)(randomValue % 3)) & 0xff;
    }
    context->messageId = context->messageId + messageVariant;
}
