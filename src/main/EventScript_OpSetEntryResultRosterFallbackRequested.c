#include "event_script_opcode.h"
extern void EventScript_SetEntryResultRosterFallbackRequested(s32 fallbackRequested);
s32 EventScript_OpSetEntryResultRosterFallbackRequested(EventScriptContext *self, u8 *cmd) {
    EventScript_SetEntryResultRosterFallbackRequested(cmd[2] != 0);
    return 0x10;
}
