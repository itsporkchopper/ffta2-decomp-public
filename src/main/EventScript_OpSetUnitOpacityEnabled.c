#include "event_script_opcode.h"
extern void EventScript_SetAllUnitOpacityEnabled(s32 a, s32 b);
extern u32 Unit_ResolveSelector(u32 a);
extern void EventScript_SetUnitOpacityEnabled(u32 a, s32 b, s32 c);
s32 EventScript_OpSetUnitOpacityEnabled(EventScriptContext *self, u8 *command) {
    s32 b3 = command[3];
    s32 a = (b3 & 1) != 0;
    s32 b = ((b3 >> 1) & 1) != 0;
    if (command[2] == 0xff) {
        EventScript_SetAllUnitOpacityEnabled(a, b);
    } else {
        EventScript_SetUnitOpacityEnabled(Unit_ResolveSelector(command[2]), a, b);
    }
    return 0x10;
}
