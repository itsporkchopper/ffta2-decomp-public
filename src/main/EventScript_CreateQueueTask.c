#include "types.h"
typedef struct { u32 manager; u32 queueTask; } G;
extern G gEventScriptManagerControl;
extern void EventScript_UpdateQueueTask();
extern u32 Task_Create();
void EventScript_CreateQueueTask(void)
{
    gEventScriptManagerControl.queueTask = Task_Create(2, EventScript_UpdateQueueTask, 0, 0x82);
}
