#include "event_script_context.h"
#include "types.h"
#include "event_script_task.h"
extern u32 SaveData_GetByteVariable(u32 variableIndex);
extern u32 EventScript_ResolvePlacementTemplateIndex(u32 templateSelector);
extern u32 EventScript_GetEntryDataHeaderValue(u32 headerFieldIndex);
extern void EventScript_UpdateUnitEntranceTask(TaskRecord *task);
TaskRecord *EventScript_CreateUnitEntranceTask(struct EventScriptContext *eventContext, u8 *command)
{
    TaskRecord *task = EventScript_CreateTask(0x50, EventScript_UpdateUnitEntranceTask, eventContext->task->id, eventContext);
    EventScriptTaskContext *entranceContext = task->context;
    u32 v;
    entranceContext->state = 0;
    entranceContext->unitEntrance.assignedSelector = command[2];
    v = command[3];
    if (v >= 0xc4) v = SaveData_GetByteVariable(v);
    v = EventScript_ResolvePlacementTemplateIndex(v);
    entranceContext->unitEntrance.placementTemplateIndex = v;
    if ((v & 0xff) == 0xff) entranceContext->unitEntrance.placementTemplateIndex = 0;
    entranceContext->unitEntrance.tileX = command[4];
    entranceContext->unitEntrance.tileY = command[5];
    entranceContext->unitEntrance.entranceDirection = command[6];
    entranceContext->unitEntrance.entranceOffset = command[7];
    entranceContext->unitEntrance.moveViewToEntrance = command[8] & 1;
    entranceContext->unitEntrance.useTransitionEfx = (command[8] >> 1) & 1;
    if ((u8)((command[8] >> 2) & 1)) entranceContext->unitEntrance.entranceSoundSelector = command[9] | 0x80;
    if (entranceContext->unitEntrance.tileX >= 0xc4) entranceContext->unitEntrance.tileX = SaveData_GetByteVariable(entranceContext->unitEntrance.tileX);
    if (entranceContext->unitEntrance.tileY >= 0xc4) entranceContext->unitEntrance.tileY = SaveData_GetByteVariable(entranceContext->unitEntrance.tileY);
    if (entranceContext->unitEntrance.entranceDirection >= 0xc4) entranceContext->unitEntrance.entranceDirection = SaveData_GetByteVariable(entranceContext->unitEntrance.entranceDirection);
    if (entranceContext->unitEntrance.entranceOffset >= 0xc4) entranceContext->unitEntrance.entranceOffset = SaveData_GetByteVariable(entranceContext->unitEntrance.entranceOffset);
    v = EventScript_GetEntryDataHeaderValue(2) & 0xff;
    if (entranceContext->unitEntrance.placementTemplateIndex > (s32)v - 1) entranceContext->unitEntrance.placementTemplateIndex = v - 1;
    return task;
}
