#include "event_script_opcode.h"
extern void Battle_MarkEligibleUnitsForEntryPlacement(void);
s32 EventScript_OpMarkEligibleUnitsForEntryPlacement(EventScriptContext *context, u8 *command) { Battle_MarkEligibleUnitsForEntryPlacement(); return 0x10; }
