#include "event_script_opcode.h"
extern void EventScript_CreateArgumentMessageWindowTask(void);
s32 EventScript_OpCreateArgumentMessageWindowTask(EventScriptContext *context, u8 *command) { EventScript_CreateArgumentMessageWindowTask(); return 0x13; }
