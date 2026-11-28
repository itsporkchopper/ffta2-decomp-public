#include "event_script_opcode.h"
extern void EventScript_CreateUnitEntranceTask(void);
s32 EventScript_OpCreateUnitEntranceTask(EventScriptContext *context, u8 *command) { EventScript_CreateUnitEntranceTask(); return 0x13; }
