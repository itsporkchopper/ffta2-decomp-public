#include "event_script_opcode.h"
extern void EventScript_SetSavedEventState(u16 eventState);
s32 EventScript_OpSetSavedEventState(EventScriptContext *scriptContext, u8 *command) {
    EventScript_SetSavedEventState(command[2] | (command[3] << 8));
    return 0x10;
}
