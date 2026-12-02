#include "event_script_opcode.h"
extern s32 Unit_ResolveSelector(u32 selector);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern void Unit_UpdateAdjacentSavedTileFlags(s32 unit, u32 tileFlagField, u32 setNotClear, u32 flagValue);
static inline BOOL z(s32 unit) { return Unit_GetProperty(unit, 6) == 0; }
s32 EventScript_OpUpdateAdjacentSavedTileFlags(EventScriptContext *scriptContext, u8 *command) {
    s32 unit = Unit_ResolveSelector(command[4]);
    if (z(unit)) return 0x10;
    Unit_UpdateAdjacentSavedTileFlags(unit, 1, command[2], command[3]);
    return 0x10;
}
