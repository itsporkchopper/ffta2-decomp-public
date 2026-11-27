#include "types.h"
extern s32 Battle_HasUnitPlacementCapacity(s32 a);
s32 func_021139ac(s32 a)
{
    s32 r = 0;
    if (Battle_HasUnitPlacementCapacity((s16)a) != 0) r = 1;
    return r;
}
