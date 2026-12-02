#include "save_data.h"

extern s32 Battle_CountUnitMatches(s32, s32, s32, s32);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);

BOOL Battle_HasUnitPlacementCapacity(s32 placementCapacity)
{
    if (placementCapacity < 0) {
        placementCapacity = 12 - Battle_CountUnitMatches(4, 0, 0, 0);
        placementCapacity -= Battle_CountUnitMatches(1, 0, 0, 0);
        if (placementCapacity > 6) placementCapacity = 6;
    }
    if (SaveData_GetSecondaryBlockThunk()->controlFlags.bit10) {
        placementCapacity -= 3;
    }
    return placementCapacity > Battle_CountUnitMatches(2, 1, 0, 0);
}
