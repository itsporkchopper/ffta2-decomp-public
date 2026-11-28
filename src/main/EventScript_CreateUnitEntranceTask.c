#include "types.h"
typedef struct { u8 pad[13]; u8 taskState; u8 pad2[0x36]; u8 assignedSelector, placementTemplateIndex, tileX, tileY, entranceDirection, entranceOffset, f4a, useTransitionEfx, moveViewToEntrance, entranceSoundSelector; } O;
typedef struct { u8 pad[8]; O *taskContext; } R;
extern R *EventScript_CreateTask(u32 contextByteCount, void *entryPoint, s32 taskId, u32 *parentContext);
extern u32 SaveData_GetByteVariable(u32 variableIndex);
extern u32 EventScript_ResolvePlacementTemplateIndex(void);
extern u32 EventScript_GetEntryDataHeaderValue(u32 headerFieldIndex);
extern void EventScript_UpdateUnitEntranceTask(void);
R *EventScript_CreateUnitEntranceTask(u32 *eventContext, u8 *command)
{
    R *task = EventScript_CreateTask(0x50, EventScript_UpdateUnitEntranceTask, *(s16 *)eventContext[1], eventContext);
    O *entranceContext = task->taskContext;
    u32 v;
    entranceContext->taskState = 0;
    entranceContext->assignedSelector = command[2];
    v = command[3];
    if (v >= 0xc4) SaveData_GetByteVariable(v);
    v = EventScript_ResolvePlacementTemplateIndex();
    entranceContext->placementTemplateIndex = v;
    if ((v & 0xff) == 0xff) entranceContext->placementTemplateIndex = 0;
    entranceContext->tileX = command[4];
    entranceContext->tileY = command[5];
    entranceContext->entranceDirection = command[6];
    entranceContext->entranceOffset = command[7];
    entranceContext->moveViewToEntrance = command[8] & 1;
    entranceContext->useTransitionEfx = (command[8] >> 1) & 1;
    if ((u8)((command[8] >> 2) & 1)) entranceContext->entranceSoundSelector = command[9] | 0x80;
    if (entranceContext->tileX >= 0xc4) entranceContext->tileX = SaveData_GetByteVariable(entranceContext->tileX);
    if (entranceContext->tileY >= 0xc4) entranceContext->tileY = SaveData_GetByteVariable(entranceContext->tileY);
    if (entranceContext->entranceDirection >= 0xc4) entranceContext->entranceDirection = SaveData_GetByteVariable(entranceContext->entranceDirection);
    if (entranceContext->entranceOffset >= 0xc4) entranceContext->entranceOffset = SaveData_GetByteVariable(entranceContext->entranceOffset);
    v = EventScript_GetEntryDataHeaderValue(2) & 0xff;
    if (entranceContext->placementTemplateIndex > (s32)v - 1) entranceContext->placementTemplateIndex = v - 1;
    return task;
}
