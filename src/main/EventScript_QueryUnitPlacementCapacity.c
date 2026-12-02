#include "types.h"
extern s32 Battle_HasUnitPlacementCapacity(s32 placementCapacity);
s32 EventScript_QueryUnitPlacementCapacity(s32 placementCapacity)
{
    s32 hasPlacementCapacity = 0;
    if (Battle_HasUnitPlacementCapacity((s16)placementCapacity) != 0) hasPlacementCapacity = 1;
    return hasPlacementCapacity;
}
