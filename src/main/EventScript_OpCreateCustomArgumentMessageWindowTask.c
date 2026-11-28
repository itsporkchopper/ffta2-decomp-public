#include "event_script_opcode.h"
extern void EventScript_CreateCustomArgumentMessageWindowTask(void);
s32 EventScript_OpCreateCustomArgumentMessageWindowTask(EventScriptContext *context, u8 *command) {
    EventScript_CreateCustomArgumentMessageWindowTask();
    return 0x13;
}
