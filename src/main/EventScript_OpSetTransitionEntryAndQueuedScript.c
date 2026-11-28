#include "event_script_opcode.h"
extern void EventScript_SetTransitionResourceEntryId(u16 a);
extern void EventScript_SetTransitionQueuedScriptId(u32 a);
s32 EventScript_OpSetTransitionEntryAndQueuedScript(EventScriptContext *self, u8 *p) {
    u32 c = p[4];
    EventScript_SetTransitionResourceEntryId(p[2] | (p[3] << 8));
    EventScript_SetTransitionQueuedScriptId(c);
    return 0x10;
}
