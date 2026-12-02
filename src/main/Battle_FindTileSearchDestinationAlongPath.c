#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u16 pathCost; u8 predecessorTileX; u8 predecessorTileY; } TileSearchGridNodeView;
extern TileSearchGridNodeView *Battle_GetTileSearchNode(void *, s32, s32);
extern s32 Battle_IsTileSearchDestinationAllowed(void *, s32, s32, u32);
s32 Battle_FindTileSearchDestinationAlongPath(void *tileSearchRequest, u8 x, u8 y, u8 *destinationXOut, u8 *destinationYOut, u16 searchNodeValueLimit)
{
    s32 pathTileX;
    s32 pathTileY;
    TileSearchGridNodeView *searchNode;
    s32 sy = y;
    pathTileX = x;
    pathTileY = y;
    if (Battle_IsTileSearchDestinationAllowed(tileSearchRequest, x, y, 0xff) == 0) return 0;
    for (;;) {
        searchNode = Battle_GetTileSearchNode(tileSearchRequest, pathTileX, pathTileY);
        if (Battle_IsTileSearchDestinationAllowed(tileSearchRequest, pathTileX, pathTileY, searchNodeValueLimit) != 0) {
            *destinationXOut = pathTileX;
            *destinationYOut = pathTileY;
            break;
        }
        if (searchNode->pathCost == 0) {
            *destinationXOut = x;
            *destinationYOut = sy;
            break;
        }
        pathTileX = searchNode->predecessorTileX;
        pathTileY = searchNode->predecessorTileY;
    }
    return 1;
}
