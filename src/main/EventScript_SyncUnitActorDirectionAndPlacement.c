#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot();
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
static inline BOOL m8(u32 a, u32 m) { return (Unit_GetProperty(a, 8) & m) != 0; }
void EventScript_SyncUnitActorDirectionAndPlacement(u32 a)
{
    s32 n;
    if (z6(a)) return;
    n = 0;
    if (m8(a, 0x20)) {
        if (m8(a, 0x80)) n = 1;
    }
    if (n) return;
    UnitActor_CopyDirectionAndPlacementToBattleSlot(a);
}
