#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot();
static inline BOOL z6(u32 unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline BOOL m8(u32 unit, u32 flagMask) { return (Unit_GetProperty(unit, 8) & flagMask) != 0; }
void EventScript_SyncUnitActorDirectionAndPlacement(u32 unit)
{
    s32 unitFlagsBits5And7Set;
    if (z6(unit)) return;
    unitFlagsBits5And7Set = 0;
    if (m8(unit, 0x20)) {
        if (m8(unit, 0x80)) unitFlagsBits5And7Set = 1;
    }
    if (unitFlagsBits5And7Set) return;
    UnitActor_CopyDirectionAndPlacementToBattleSlot(unit);
}
