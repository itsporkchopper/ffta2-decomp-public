#include "types.h"
extern BOOL Unit_IsType89(u32);
extern BOOL Unit_UsesThreeByTwoFootprint(u32);
extern BOOL Unit_UsesThreeByThreeFootprint(u32);
extern u8 *Unit_GetProperty(u32, u32);
void Unit_SetBattleDirectionIfAllowed(u32 a, u8 b)
{
    if (Unit_IsType89(a)) return;
    if (Unit_UsesThreeByTwoFootprint(a)) return;
    if (Unit_UsesThreeByThreeFootprint(a)) return;
    Unit_GetProperty(a, 1)[10] = b;
}
