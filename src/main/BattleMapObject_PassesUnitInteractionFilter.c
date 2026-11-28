#include "types.h"
#pragma opt_propagation off
extern s32 Unit_UsesMovementModeFour(void *);
extern s32 Unit_TestStateFlagOne(void *);
extern s32 Unit_HasMapObjectInteractionExclusionAbility(void *);
extern s32 Unit_GetProperty(void *, s32);

s32 BattleMapObject_PassesUnitInteractionFilter(void *o)
{
    s32 fl;
    if (Unit_UsesMovementModeFour(o) != 0) return 0;
    if (Unit_TestStateFlagOne(o) != 0) return 0;
    if (Unit_HasMapObjectInteractionExclusionAbility(o) != 0) return 0;
    fl = Unit_GetProperty(o, 0x29) == 0x372 ? 0 : (fl = 0, 1);
    return fl;
}
