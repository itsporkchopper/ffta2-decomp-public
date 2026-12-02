#include "types.h"
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
s32 Unit_CompareAssignedNumbers(u32 *leftEntry, u32 *rightEntry) {
    u32 rightUnit = *rightEntry;
    u32 leftNumber = Unit_GetProperty(*leftEntry, 7);
    return leftNumber - Unit_GetProperty(rightUnit, 7);
}
