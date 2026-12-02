#include "event_script_opcode.h"
extern void EventScript_ApplySceneUnitCountAndFlagChecks(s32 defaultResult);
s32 EventScript_OpApplySceneUnitCountAndFlagChecks(EventScriptContext *self, u8 *cmd) {
    EventScript_ApplySceneUnitCountAndFlagChecks(0);
    return 0x10;
}
