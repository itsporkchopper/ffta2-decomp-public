#include "types.h"
extern void *Unit_GetBattleSlotProperty(void *a, s32 b);
extern void Map_IsTileAllowedForMovementProfile(void *a, void *b, void *c);
void Unit_IsTileTraversable(void *a, void *b, void *c)
{
    void *r = Unit_GetBattleSlotProperty(a, 0x45);
    Map_IsTileAllowedForMovementProfile(r, b, c);
}
