#include "event_script_opcode.h"
extern void EventScript_KillThreads();
s32 EventScript_OpKillThreads(EventScriptContext *context, u8 *command) { EventScript_KillThreads(); return 0x10; }
