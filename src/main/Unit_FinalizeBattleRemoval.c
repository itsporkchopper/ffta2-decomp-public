#include "types.h"
#include "unit.h"
extern u32 Unit_GetProperty(void *unit, s32 propertyId);
extern void Unit_ClearBattlePlacementState(void *unit);
extern void Unit_RemoveFromBattle(void *unit);
extern s32 Unit_IsTypeRange9DToA2(void *a);
extern void Unit_ResetTypeAndBaseProperties(void *unit);
static inline BOOL tst(void *p) { return (Unit_GetProperty(p, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
void Unit_FinalizeBattleRemoval(void *o)
{
    Unit_ClearBattlePlacementState(o);
    if (tst(o)) {
        Unit_RemoveFromBattle(o);
        return;
    }
    if (Unit_IsTypeRange9DToA2(o) == 0) return;
    Unit_ResetTypeAndBaseProperties(o);
}
