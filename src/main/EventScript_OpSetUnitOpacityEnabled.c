#include "event_script_opcode.h"
extern void EventScript_SetAllUnitOpacityEnabled(s32 opacityEnabled, s32 useAlphaFactor);
extern u32 Unit_ResolveSelector(u32 selector);
extern void EventScript_SetUnitOpacityEnabled(u32 unit, s32 opacityEnabled, s32 useAlphaFactor);
s32 EventScript_OpSetUnitOpacityEnabled(EventScriptContext *self, u8 *command) {
    s32 opacityFlags = command[3];
    s32 opacityEnabled = (opacityFlags & 1) != 0;
    s32 useAlphaFactor = ((opacityFlags >> 1) & 1) != 0;
    if (command[2] == 0xff) {
        EventScript_SetAllUnitOpacityEnabled(opacityEnabled, useAlphaFactor);
    } else {
        EventScript_SetUnitOpacityEnabled(Unit_ResolveSelector(command[2]), opacityEnabled, useAlphaFactor);
    }
    return 0x10;
}
