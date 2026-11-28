#include "event_script_opcode.h"
extern void EventScript_SetOrClearEntryMapping(u32 a, s32 b);
s32 EventScript_OpSetOrClearEntryMapping(EventScriptContext *self, u8 *cmd) {
    EventScript_SetOrClearEntryMapping((u16)(cmd[3] | (cmd[4] << 8)), cmd[2]);
    return 0x10;
}
