#include "event_script_opcode.h"
extern u32 EventScript_GetSavedEntryDataSelection(void);
extern void ResourceLoad_BeginEntryDataPairLoads(u32, u32);
extern void ResourceLoad_PollEntryDataPairLoads(void);
s32 EventScript_OpBeginEntryDataPairLoads(EventScriptContext *opcodeContext, u8 *p)
{
    u32 *o = (u32 *)opcodeContext;
    u32 v = (u16)(p[2] | (p[3] << 8));
    if (v == 0) v = 1;
    if (v == 0xffff) v = EventScript_GetSavedEntryDataSelection();
    if (v == 0xffff) return 0x10;
    ResourceLoad_BeginEntryDataPairLoads(v, 7);
    o[7] = (u32)ResourceLoad_PollEntryDataPairLoads;
    return 0x15;
}
