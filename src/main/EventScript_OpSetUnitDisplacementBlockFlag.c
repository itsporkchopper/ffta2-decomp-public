#include "event_script_opcode.h"
#include "battle_slot.h"
extern u8 *Unit_ResolveSelector(s32 selector);
extern BattleSlot *Unit_GetProperty(u8 *unit, s32 propertyId);
s32 EventScript_OpSetUnitDisplacementBlockFlag(EventScriptContext *self, u8 *cmd) {
    BattleSlot *battleSlot = Unit_GetProperty(Unit_ResolveSelector(cmd[2]), 1);
    if (battleSlot != 0) {
        if (cmd[3] != 0) {
            battleSlot->flags |= 0x4000;
        } else {
            battleSlot->flags &= ~0x4000;
        }
    }
    return 0x10;
}
