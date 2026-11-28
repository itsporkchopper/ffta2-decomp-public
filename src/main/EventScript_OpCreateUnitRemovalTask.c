#include "event_script_opcode.h"
extern void EventScript_CreateUnitRemovalTask(void);
s32 EventScript_OpCreateUnitRemovalTask(EventScriptContext *context, u8 *command) { EventScript_CreateUnitRemovalTask(); return 0x13; }
