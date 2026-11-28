#include "event_script_opcode.h"
extern void EventScript_DispatchValueQuery(u32, u32, u32, u32);
extern void EventScript_SetResult(void);
s32 EventScript_OpQueryTernaryValue(EventScriptContext *o, u8 *p)
{
    EventScript_DispatchValueQuery(p[2], (u16)(p[3] | (p[4] << 8)), (u16)(p[5] | (p[6] << 8)), (u16)(p[7] | (p[8] << 8)));
    EventScript_SetResult();
    return 0x10;
}
