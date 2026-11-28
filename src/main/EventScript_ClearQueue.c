#include "types.h"
typedef struct { u8 p[7]; s8 queueCount; s16 queuedScriptIds[6]; } Q;
extern Q *SaveData_GetEventState(void);
extern void MI_CpuFill8(void *, s32, s32);
void EventScript_ClearQueue(void)
{
    Q *eventState = SaveData_GetEventState();
    eventState->queueCount = 0;
    MI_CpuFill8(eventState->queuedScriptIds, 0, 0xc);
}
