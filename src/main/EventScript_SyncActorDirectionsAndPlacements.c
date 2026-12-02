#include "battle_slot.h"
extern BattleSlot *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty();
extern u32 Unit_GetProperty(u32, u32);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot();
static inline BOOL z6(u32 unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline BOOL m8(u32 unit, u32 flagMask) { return (Unit_GetProperty(unit, 8) & flagMask) != 0; }
void EventScript_SyncActorDirectionsAndPlacements(void)
{
    BattleSlot *battleSlot;
    u32 unit;
    s32 i;
    s32 unitFlagsBits5And7Set;
    battleSlot = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (!z6(unit)) {
        unitFlagsBits5And7Set = 0;
        if (m8(unit, 0x20)) {
            if (m8(unit, 0x80)) unitFlagsBits5And7Set = 1;
        }
        if (!unitFlagsBits5And7Set) UnitActor_CopyDirectionAndPlacementToBattleSlot(unit);
    }
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
}
