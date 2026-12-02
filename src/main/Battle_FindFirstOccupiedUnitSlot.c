#include "types.h"
extern s32 Battle_FindNextOccupiedUnitSlot(s32 i);
s32 Battle_FindFirstOccupiedUnitSlot(void) { return Battle_FindNextOccupiedUnitSlot(-1); }
