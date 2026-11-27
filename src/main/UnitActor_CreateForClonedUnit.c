#include "types.h"
extern u32 Unit_CloneRecord(u32 a);
extern void Unit_PlaceInBattle(u32 a, s32 b, s32 c, s32 d);
extern u32 UnitActor_GetOrCreate(u32 a, u32 b, u32 c, u32 d, u32 e);
u32 UnitActor_CreateForClonedUnit(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    u32 p = Unit_CloneRecord(b);
    Unit_PlaceInBattle(p, 0xff, 0xff, 0);
    return UnitActor_GetOrCreate(a, p, c, d, e);
}
