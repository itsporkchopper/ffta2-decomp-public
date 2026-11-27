#include "types.h"
extern s32 Unit_GetProperty(s32 a, s32 b);
extern s32 func_020c37a8(s32 a);
extern s32 Ability_UsesMapObjectPlacementTargeting(s32 a);
extern void func_020a0798(s32 a);
static inline s32 chk(s32 a)
{
    return (Unit_GetProperty(a, 8) & 1) != 0;
}
void MapCursor_SetModeForAbility(s32 a, s32 b, s32 c)
{
    if (chk(a) && func_020c37a8(a) != 0 && Ability_UsesMapObjectPlacementTargeting(b) != 0) {
        func_020a0798(0);
        return;
    }
    func_020a0798(c);
}
