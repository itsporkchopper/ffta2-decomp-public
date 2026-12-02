#include "types.h"
extern BOOL Unit_IsNeukhiaCore(u32);
extern BOOL Unit_UsesThreeByTwoFootprint(u32);
extern BOOL Unit_UsesThreeByThreeFootprint(u32);
extern u8 *Unit_GetProperty(u32, u32);
void Unit_SetBattleDirectionIfAllowed(u32 unit, u8 direction)
{
    if (Unit_IsNeukhiaCore(unit)) return;
    if (Unit_UsesThreeByTwoFootprint(unit)) return;
    if (Unit_UsesThreeByThreeFootprint(unit)) return;
    Unit_GetProperty(unit, 1)[10] = direction;
}
