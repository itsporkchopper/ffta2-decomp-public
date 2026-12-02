#include "types.h"
#include "save_data.h"
extern SaveEventState *SaveData_GetEventState(void);
extern void MI_CpuFill8(void *, s32, s32);
void EventScript_ClearQueue(void)
{
    SaveEventState *eventState = SaveData_GetEventState();
    eventState->queueCount = 0;
    MI_CpuFill8(eventState->queuedScriptIds, 0, 0xc);
}
