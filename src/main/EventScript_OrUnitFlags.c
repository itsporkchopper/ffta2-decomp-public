#include "event_script_opcode.h"
#include "unit.h"
extern s32 Unit_ResolveSelector(u32 selector);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
static inline BOOL z(s32 unit) { return Unit_GetProperty(unit, 6) == 0; }
s32 EventScript_OrUnitFlags(EventScriptContext *scriptContext, u8 *command) {
    Unit *unit = (Unit *)Unit_ResolveSelector(command[2]);
    if (!z((s32)unit)) {
        unit->flags = unit->flags | (u16)(command[3] | (command[4] << 8));
    }
    return 0x10;
}
