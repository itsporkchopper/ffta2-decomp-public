#include "event_script_opcode.h"
extern void EventScript_CreateUnitEntranceTask(void);
s32 EventScript_OpStartUnitEntranceAndWait(EventScriptContext *self, u8 *cmd) {
    EventScript_CreateUnitEntranceTask();
    return 0x13;
}
