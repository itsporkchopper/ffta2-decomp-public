#include "types.h"
extern s32 Unit_GetProperty(s32 a, s32 b);
extern s32 Battle_UsesAutomaticUnitCommandInput(s32 a);
extern s32 Ability_UsesMapObjectPlacementTargeting(s32 a);
extern void MapCursor_SetMode(s32 a);
static inline s32 chk(s32 a)
{
    return (Unit_GetProperty(a, 8) & 1) != 0;
}
void MapCursor_SetModeForAbility(s32 a, s32 b, s32 c)
{
    if (chk(a) && Battle_UsesAutomaticUnitCommandInput(a) != 0 && Ability_UsesMapObjectPlacementTargeting(b) != 0) {
        MapCursor_SetMode(0);
        return;
    }
    MapCursor_SetMode(c);
}
