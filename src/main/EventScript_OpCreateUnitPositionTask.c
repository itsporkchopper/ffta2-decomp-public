#include "event_script_opcode.h"
extern void EventScript_CreateUnitPositionTask(void);
s32 EventScript_OpCreateUnitPositionTask(EventScriptContext *context, u8 *command) {
    EventScript_CreateUnitPositionTask();
    return 0x13;
}
