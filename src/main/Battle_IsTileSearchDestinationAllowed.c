#include "battle_context.h"
typedef struct { u8 pad[0x10]; u8 widthTiles; u8 heightTiles; u8 pad2[2]; u8 movementProfile[1]; } TileSearchRequestPrefixView;
typedef struct { u16 pathCost; u8 predecessorTileX; u8 predecessorTileY; } TileSearchGridNodeView;
extern TileSearchGridNodeView *Battle_GetTileSearchNode();
extern s32 Map_IsTileAllowedForMovementProfile();
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindUnitAtTile();
BOOL Battle_IsTileSearchDestinationAllowed(TileSearchRequestPrefixView *tileSearchRequest, s32 x, s32 y, u32 searchNodeValueLimit)
{
    TileSearchGridNodeView *tileSearchNode;
    if (x < 0 || y < 0 || !(x < tileSearchRequest->widthTiles && y < tileSearchRequest->heightTiles)) return 0;
    tileSearchNode = Battle_GetTileSearchNode(tileSearchRequest, x, y);
    if (tileSearchNode->pathCost > searchNodeValueLimit) return 0;
    if (tileSearchNode->pathCost == 0) return 1;
    if (tileSearchNode->predecessorTileX == x && tileSearchNode->predecessorTileY == y) return 1;
    if (Map_IsTileAllowedForMovementProfile(tileSearchRequest->movementProfile, (s8)x, (s8)y) == 0) return 0;
    switch ((s32)UnitActor_FindUnitAtTile(&Battle_GetContext()->actorManager, (u8)x, (u8)y)) {
    default: return 0;
    case 0: return 1;
    }
}
