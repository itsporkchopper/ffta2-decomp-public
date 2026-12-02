#include "unit_actor_movement.h"
typedef struct { u8 pad[0x14]; u8 mode; } TileSearchRequestPrefixView;
typedef struct { u16 pathCost; u8 predecessorTileX; u8 predecessorTileY; } TileSearchGridNodeView;
extern TileSearchGridNodeView *Battle_GetTileSearchNode();
#pragma opt_lifetimes off
s32 Battle_BuildTileSearchPath(void *request,
    UnitActorMovementCommand *movementCommands, s32 destinationTileX, s32 destinationTileY)
{
    TileSearchRequestPrefixView *tileSearchRequest = request;
    s32 n;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    TileSearchGridNodeView *searchNode;
    x = destinationTileX;
    y = destinationTileY;
    n = 0;
    do {
        searchNode = Battle_GetTileSearchNode(tileSearchRequest, x, y);
        n++;
        x = searchNode->predecessorTileX;
        y = searchNode->predecessorTileY;
    } while (searchNode->pathCost != 0);
    if (movementCommands != 0) {
        i = n - 1;
        if (i < 0) return n;
        movementCommands[i].opcode = 0xff;
        movementCommands[i].destinationTileX = destinationTileX;
        movementCommands[i].destinationTileY = destinationTileY;
        if (i > 0) {
            j = i - 1;
            searchNode = Battle_GetTileSearchNode(tileSearchRequest, destinationTileX, destinationTileY);
            x = searchNode->predecessorTileX;
            y = searchNode->predecessorTileY;
            do {
                searchNode = Battle_GetTileSearchNode(tileSearchRequest, x, y);
                movementCommands[j].destinationTileX = destinationTileX;
                movementCommands[j].destinationTileY = destinationTileY;
                destinationTileX = x;
                destinationTileY = y;
                j--;
                x = searchNode->predecessorTileX;
                y = searchNode->predecessorTileY;
                if (j < 0) break;
            } while (searchNode->pathCost != 0);
        }
    }
    if (tileSearchRequest->mode == 3 && n > 1 && n < 3) {
        n++;
        if (movementCommands != 0) {
            UnitActorMovementCommand *oldTerminator = &movementCommands[n - 2];
            UnitActorMovementCommand *newTerminator = &movementCommands[n - 1];
            *newTerminator = *oldTerminator;
            oldTerminator->opcode = 0;
        }
    }
    return n;
}
