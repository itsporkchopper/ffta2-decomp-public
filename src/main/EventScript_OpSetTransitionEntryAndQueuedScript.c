#include "event_script_opcode.h"
extern void EventScript_SetTransitionResourceEntryId(u16 a);
extern void EventScript_SetTransitionQueuedScriptId(u32 a);
s32 EventScript_OpSetTransitionEntryAndQueuedScript(EventScriptContext *self, u8 *command) {
    u32 c = command[4];
    EventScript_SetTransitionResourceEntryId(command[2] | (command[3] << 8));
    EventScript_SetTransitionQueuedScriptId(c);
    return 0x10;
}
