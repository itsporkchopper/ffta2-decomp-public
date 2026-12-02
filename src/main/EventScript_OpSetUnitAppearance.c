#include "event_script_opcode.h"
#include "event_script_task.h"
extern s32 Unit_ResolveSelector(u32 selector);
extern void EventScript_SetUnitAppearance(s32 unit, u32 appearanceKind, u32 appearanceValue, u32 d);
s32 EventScript_OpSetUnitAppearance(EventScriptContext *opcodeContext, u8 *command) {
    s32 unit = Unit_ResolveSelector(command[2]);
    u8 stepCount, appearanceKind, requestedStartValue, endValue;
    if (unit == 0) return 0x10;
    appearanceKind = command[3];
    stepCount = command[6];
    requestedStartValue = command[4];
    endValue = command[5];

    if (stepCount == 0) {
        EventScript_SetUnitAppearance(unit, appearanceKind, endValue, requestedStartValue);
        return 0x10;
    }
    EventScript_CreateUnitAppearanceTask(opcodeContext, unit, appearanceKind, requestedStartValue, endValue, stepCount);
    return 0x13;
}
