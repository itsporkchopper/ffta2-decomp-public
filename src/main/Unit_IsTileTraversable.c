#include "types.h"
extern void *Unit_GetBattleSlotProperty(void *unit, s32 propertyId);
extern s32 Map_IsTileAllowedForMovementProfile(void *movementProfile, void *x, void *y);
s32 Unit_IsTileTraversable(void *unit, void *b, void *c)
{
    void *r = Unit_GetBattleSlotProperty(unit, 0x45);
    return Map_IsTileAllowedForMovementProfile(r, b, c);
}
