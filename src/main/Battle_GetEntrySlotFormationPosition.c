#include "types.h"
void Battle_GetEntrySlotFormationPosition(s32 entrySlotIndex, u8 *formationTileXOut, u8 *formationTileYOut) {
    switch (entrySlotIndex) {
    case 0: *formationTileXOut = 1; *formationTileYOut = 2; break;
    case 1: *formationTileXOut = 1; *formationTileYOut = 1; break;
    case 2: *formationTileXOut = 0; *formationTileYOut = 1; break;
    case 3: *formationTileXOut = 2; *formationTileYOut = 1; break;
    case 4: *formationTileXOut = 0; *formationTileYOut = 0; break;
    default: *formationTileXOut = 2; *formationTileYOut = 0; break;
    }
}
