#include "types.h"
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_CreateForClonedUnit(void *, s32, s32, s32, s32);
extern s32 UnitActor_GetUnit(void);
s32 Battle_CloneUnitWithActor(s32 a, s32 b, s32 c, s32 d)
{
    if (UnitActor_CreateForClonedUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a, b, c, d) == 0) return 0;
    return UnitActor_GetUnit();
}
