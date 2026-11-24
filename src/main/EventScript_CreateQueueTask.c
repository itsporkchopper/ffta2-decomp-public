#include "types.h"
typedef struct { u32 f0; u32 f4; } G;
extern G gEventScriptManagerControl;
extern void EventScript_UpdateQueueTask();
extern u32 Task_Create();
void EventScript_CreateQueueTask(void)
{
    gEventScriptManagerControl.f4 = Task_Create(2, EventScript_UpdateQueueTask, 0, 0x82);
}
