#include "types.h"
extern u32 Battle_FindUnitCoveringTile(u32 a, u32 b, s32 c);
u32 Unit_FindAtTile(u32 a, u32 b) { return Battle_FindUnitCoveringTile(a, b, 1); }
