#include "event_script_opcode.h"
extern void EventScript_SetMenuUnitTemplateIndex(s32 templateIndex);
extern void EventScript_SetPartyMenuRosterCopyComplete(s32 copyComplete);
extern void PartyMenu_SetEntryMode(s32 entryMode);
s32 EventScript_OpPrepareTemplateUnitMenu(EventScriptContext *self, u8 *cmd) {
    EventScript_SetMenuUnitTemplateIndex(cmd[3]);
    EventScript_SetPartyMenuRosterCopyComplete(0);
    PartyMenu_SetEntryMode(1);
    return 0x10;
}
