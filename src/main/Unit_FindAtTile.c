#include "types.h"
extern u32 Battle_FindUnitCoveringTile(u32 x, u32 y, s32 chk);
u32 Unit_FindAtTile(u32 tileX, u32 tileY) { return Battle_FindUnitCoveringTile(tileX, tileY, 1); }
