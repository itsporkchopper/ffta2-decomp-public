#include "event_script_opcode.h"
extern u32 Unit_ResolveSelector(u32 selector);
extern void UnitActor_SetDepthOffsetByUnit(u32 unit, s32 depthOffset);
s32 EventScript_OpSetUnitDepthOffset(EventScriptContext *self, u8 *command) {
    s32 depthOffset = (s8)command[3];
    u32 selector = command[2];
    u32 unit = Unit_ResolveSelector(selector);
    UnitActor_SetDepthOffsetByUnit(unit, depthOffset);
    return 0x10;
}
