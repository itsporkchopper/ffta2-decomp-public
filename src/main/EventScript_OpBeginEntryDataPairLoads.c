#include "event_script_context.h"
extern u16 EventScript_GetSavedEntryDataSelection(void);
extern void ResourceLoad_BeginEntryDataPairLoads(u32, u32);
extern s32 ResourceLoad_PollEntryDataPairLoads(void);
s32 EventScript_OpBeginEntryDataPairLoads(EventScriptContext *opcodeContext, u8 *command)
{
    u32 entryDataSelection = (u16)(command[2] | (command[3] << 8));
    if (entryDataSelection == 0) entryDataSelection = 1;
    if (entryDataSelection == 0xffff) entryDataSelection = EventScript_GetSavedEntryDataSelection();
    if (entryDataSelection == 0xffff) return 0x10;
    ResourceLoad_BeginEntryDataPairLoads(entryDataSelection, 7);
    opcodeContext->waitPredicate = ResourceLoad_PollEntryDataPairLoads;
    return 0x15;
}
