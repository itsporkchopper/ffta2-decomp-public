#include "types.h"
extern u32 Unit_GetProperty(void *a, s32 b);
extern void Unit_ClearBattlePlacementState(void *a);
extern void Unit_RemoveFromBattle(void *a);
extern s32 Unit_IsTypeRange9DToA2(void *a);
extern void Unit_ResetTypeAndBaseProperties(void *a);
static inline BOOL tst(void *p) { return (Unit_GetProperty(p, 8) & 1) != 0; }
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
