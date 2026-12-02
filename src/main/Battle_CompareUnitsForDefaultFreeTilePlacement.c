#include "types.h"
extern u8 *Unit_GetBattleSlotProperty(u32 unit, s32 propertyId);
s32 Battle_CompareUnitsForDefaultFreeTilePlacement(u32 *left, u32 *right)
{
    u32 leftUnit = *left;
    u32 rightUnit = *right;
    u8 *leftMovementProfile, *rightMovementProfile;
    s32 leftMovementMode, rightMovementMode;
    if (leftUnit == rightUnit) return 0;
    if (leftUnit == 0) return 1;
    if (rightUnit == 0) return -1;
    leftMovementProfile = Unit_GetBattleSlotProperty(leftUnit, 0x45);
    rightMovementProfile = Unit_GetBattleSlotProperty(rightUnit, 0x45);
    rightMovementMode = rightMovementProfile[1];
    leftMovementMode = leftMovementProfile[1];
    if (leftMovementMode == rightMovementMode) return 0;
    if (leftMovementMode != 0 && leftMovementMode != 1) goto a;
    return -1;
a:
    if (rightMovementMode != 0 && rightMovementMode != 1) goto b;
    return -1;
b:
    if (leftMovementMode == 2) return -1;
    if (rightMovementMode == 2) return 1;
    if (leftMovementMode == 3) return -1;
    if (rightMovementMode == 3) return 1;
    if (leftMovementMode == 4) return -1;
    if (rightMovementMode == 4) return 1;
    return 0;
}
