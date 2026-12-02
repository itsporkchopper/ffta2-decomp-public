#include "event_script_opcode.h"
#include "event_script_task.h"
s32 EventScript_OpStartUnitEntranceAndWait(EventScriptContext *self, u8 *cmd) {
    EventScript_CreateUnitEntranceTask(self, cmd);
    return 0x13;
}
