#include "event_script_context.h"
extern u32 *EventScript_GetIndexedProgramData(void);
extern void MI_CpuFill8(void *, u32, u32);
void EventScript_RunIndexedProgramUntilYield(u32 programIndex)
{
    EventScriptContext context;
    u32 *indexedProgramData = EventScript_GetIndexedProgramData();
    u8 *programBase = (u8 *)indexedProgramData + indexedProgramData[programIndex];
    MI_CpuFill8(&context, 0, sizeof(context));
    context.commandOffset = 0;
    context.programBase = programBase;
    EventScript_RunUntilYield(&context);
}
