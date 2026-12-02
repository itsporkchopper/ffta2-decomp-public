#include "types.h"
extern u8 *Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
BOOL Unit_UsesMovementModeTwo(s32 a)
{
    return Unit_GetBattleSlotProperty(a, 0x45)[1] == 2;
}
