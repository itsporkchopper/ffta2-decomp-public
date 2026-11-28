#include "event_script_opcode.h"
extern void EventScript_CreateMessageWindowTask(void);
s32 EventScript_OpCreateMessageWindowTask(EventScriptContext *context, u8 *command) { EventScript_CreateMessageWindowTask(); return 0x13; }
