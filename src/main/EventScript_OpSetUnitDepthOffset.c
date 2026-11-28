#include "event_script_opcode.h"
extern u32 Unit_ResolveSelector(u32 a);
extern void UnitActor_SetDepthOffsetByUnit(u32 a, s32 b);
s32 EventScript_OpSetUnitDepthOffset(EventScriptContext *self, u8 *command) {
    s32 b = (s8)command[3];
    u32 id = command[2];
    u32 q = Unit_ResolveSelector(id);
    UnitActor_SetDepthOffsetByUnit(q, b);
    return 0x10;
}
