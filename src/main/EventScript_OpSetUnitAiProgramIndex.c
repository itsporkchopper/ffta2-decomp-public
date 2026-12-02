#include "event_script_opcode.h"
#include "battle_slot.h"
extern s32 Unit_ResolveSelector(u32 selector);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
static inline BOOL z(s32 unit) { return Unit_GetProperty(unit, 6) == 0; }
s32 EventScript_OpSetUnitAiProgramIndex(EventScriptContext *scriptContext, u8 *command) {
    BattleSlot *battleSlot;
    s32 unit = Unit_ResolveSelector(command[2]);
    if (z(unit)) return 0x10;
    battleSlot = (BattleSlot *)Unit_GetProperty(unit, 1);
    if (battleSlot != 0) battleSlot->aiProgramIndex = command[3] | (command[4] << 8);
    return 0x10;
}
