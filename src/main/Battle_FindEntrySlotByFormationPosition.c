#include "types.h"
s32 Battle_FindEntrySlotByFormationPosition(s32 formationTileX, s32 formationTileY) {
    if (formationTileX == 1 && formationTileY == 2) return 0;
    if (formationTileX == 1 && formationTileY == 1) return 1;
    if (formationTileX == 0 && formationTileY == 1) return 2;
    if (formationTileX == 2 && formationTileY == 1) return 3;
    if (formationTileX == 0 && formationTileY == 0) return 4;
    if (formationTileX == 2 && formationTileY == 0) return 5;
    return -1;
}
