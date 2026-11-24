#include "types.h"
typedef struct { u32 manager; u32 queueTask; } G;
extern G gEventScriptManagerControl;
extern void Task_KillById(s32);
void EventScript_DestroyQueueTask(void)
{
    Task_KillById(0x82);
    gEventScriptManagerControl.queueTask = 0;
}
