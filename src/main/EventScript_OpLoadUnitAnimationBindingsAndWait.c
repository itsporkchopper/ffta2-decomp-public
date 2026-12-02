#include "event_script_context.h"
extern s32 Unit_ResolveSelector(u32 selector);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern void UnitActor_LoadAnimationBindingsInCurrentDirectionByUnit(s32 unit, u32 animationId, u32 useAuxiliaryGraphicsBuffer);
static inline BOOL z(s32 unit) { return Unit_GetProperty(unit, 6) == 0; }
s32 EventScript_OpLoadUnitAnimationBindingsAndWait(EventScriptContext *opcodeContext, u8 *command) {
    s32 unit = Unit_ResolveSelector(command[2]);
    if (z(unit)) return 0x10;
    UnitActor_LoadAnimationBindingsInCurrentDirectionByUnit(unit, (u16)(command[3] | (command[4] << 8)), 1);
    opcodeContext->waitValue = unit;
    return 0x1c;
}
