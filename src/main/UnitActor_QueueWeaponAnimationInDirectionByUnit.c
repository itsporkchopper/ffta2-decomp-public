#include "types.h"
extern void Dir_GetDelta(s32 a, s8 *b, s8 *c);
extern void Unit_GetTilePosition(s32 a, u8 *b, u8 *c);
extern void UnitActor_QueueWeaponTileAnimationByUnit(s32 a, s32 b, s32 c);

void UnitActor_QueueWeaponAnimationInDirectionByUnit(s32 a, s32 b)
{
    s8 x, y;
    u8 p, q;
    Dir_GetDelta(b, &x, &y);
    Unit_GetTilePosition(a, &p, &q);
    p = p + x;
    q = q + y;
    UnitActor_QueueWeaponTileAnimationByUnit(a, p, q);
}
