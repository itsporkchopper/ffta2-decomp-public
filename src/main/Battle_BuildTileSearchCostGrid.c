#include "types.h"
typedef struct { u8 valid; u8 pad[3]; u32 flags; u32 w8; } TileSearchTileInfoView;
typedef struct { u8 tileX, tileY, predecessorTileX, predecessorTileY; s16 cost; u16 heightAndOccupancyPenalty; } TileSearchQueueEntry;
typedef struct { s32 tail; TileSearchQueueEntry entries[256]; } TileSearchQueueStorage;
typedef struct { s16 pathCost; u8 predecessorTileX, predecessorTileY; u16 heightAndOccupancyPenalty; } TileSearchGridNode;
typedef struct { s16 tileDeltaX, tileDeltaY; } TileSearchNeighborOffset;
typedef struct { u8 pad[0x10]; u8 widthTiles; u8 heightTiles; u8 startTileX; u8 startTileY; u8 traversalMode; u8 movementMode; u8 pad2[2]; u32 f18; } TileSearchCostGridRequestPrefixView;
extern const TileSearchNeighborOffset gBattleTileSearchNeighborOffsets[];
extern TileSearchGridNode *Battle_GetTileSearchNode();
extern void MI_CpuFill8();
extern s32 abs();
extern s32 Map_GetTileInfo(void *, u8, u8);
extern s32 Unit_FindAtTile(u8, u8);
extern s32 Map_GetTileHeightForMovementProfile();
extern s32 Battle_CanTraverseTileSearchStep();
extern TileSearchQueueEntry *Battle_FindQueuedTileSearchNode();
extern s32 Battle_ShouldReplaceTileSearchPath();
#pragma opt_strength_reduction off
static inline BOOL isb2(u8 movementMode) { return movementMode == 2; }
#pragma opt_propagation off
void Battle_BuildTileSearchCostGrid(TileSearchCostGridRequestPrefixView *searchRequest)
{
    TileSearchQueueStorage searchQueue;
    TileSearchTileInfoView neighborTileInfo;
    TileSearchTileInfoView currentTileInfo;
    TileSearchGridNode queuedPathComparisonNode;
    s32 neighborHeightForPenalty, neighborHeightForGridComparison, neighborHeightForQueueComparison;
    s32 neighborOccupied;
    s32 queueReadIndex;
    s32 occupyingUnit;
    s32 initialQueueIndex;
    s32 candidatePathCost;
    u32 neighborOffsetIndex;
    TileSearchQueueEntry *r;
    TileSearchQueueEntry *currentQueueEntry;
    TileSearchQueueEntry *startQueueEntry;
    TileSearchGridNode *startGridNode;
    s32 absoluteDeltaX;
    s32 neighborTileX, neighborTileY;
    TileSearchGridNode *n;
    searchQueue.tail = 0;
    MI_CpuFill8(searchQueue.entries, 0xff, 0x800);
    initialQueueIndex = searchQueue.tail++;
    startQueueEntry = &searchQueue.entries[initialQueueIndex];
    searchQueue.entries[initialQueueIndex].tileX = searchRequest->startTileX;
    startQueueEntry->tileY = searchRequest->startTileY;
    startQueueEntry->predecessorTileX = searchRequest->startTileX;
    startQueueEntry->predecessorTileY = searchRequest->startTileY;
    startQueueEntry->cost = 0;
    startQueueEntry->heightAndOccupancyPenalty = 0;
    startGridNode = Battle_GetTileSearchNode(searchRequest, searchQueue.entries[initialQueueIndex].tileX, startQueueEntry->tileY);
    queueReadIndex = 0;
    startGridNode->pathCost = 0;
    startGridNode->predecessorTileX = searchRequest->startTileX;
    startGridNode->predecessorTileY = searchRequest->startTileY;
    startGridNode->heightAndOccupancyPenalty = queueReadIndex;
top:
    if (searchRequest->f18 & 1) return;
    currentQueueEntry = &searchQueue.entries[queueReadIndex];
    if (currentQueueEntry->cost == -1) return;
    queueReadIndex++;
    if (queueReadIndex >= 0x100) queueReadIndex = 0;
    neighborOffsetIndex = 0;
    goto cond;
body:
    neighborTileX = currentQueueEntry->tileX + gBattleTileSearchNeighborOffsets[neighborOffsetIndex].tileDeltaX;
    neighborTileY = currentQueueEntry->tileY + gBattleTileSearchNeighborOffsets[neighborOffsetIndex].tileDeltaY;
    n = (TileSearchGridNode *)abs(gBattleTileSearchNeighborOffsets[neighborOffsetIndex].tileDeltaY);
    absoluteDeltaX = abs(gBattleTileSearchNeighborOffsets[neighborOffsetIndex].tileDeltaX);
    r = (TileSearchQueueEntry *)(absoluteDeltaX + (s32)n);
    if (searchRequest->traversalMode != 2 && searchRequest->traversalMode != 3) goto okm;
    if (absoluteDeltaX > 1 || (s32)n > 1) goto next;
okm:
    if (neighborTileX < 0 || neighborTileY < 0 || !(neighborTileX < searchRequest->widthTiles && neighborTileY < searchRequest->heightTiles)) goto next;
    if (neighborTileX == currentQueueEntry->predecessorTileX && neighborTileY == currentQueueEntry->predecessorTileY) goto next;
    n = Battle_GetTileSearchNode(searchRequest, neighborTileX, neighborTileY);
    if (Map_GetTileInfo(&neighborTileInfo, neighborTileX, neighborTileY) == 0 || neighborTileInfo.valid == 0) goto next;
    occupyingUnit = Unit_FindAtTile(neighborTileX, neighborTileY);
    neighborOccupied = 0;
    if (occupyingUnit != 0) neighborOccupied = 1;
    Map_GetTileInfo(&currentTileInfo, currentQueueEntry->tileX, currentQueueEntry->tileY);
    if (Battle_CanTraverseTileSearchStep(&neighborTileInfo, &currentTileInfo, currentQueueEntry->tileX, currentQueueEntry->tileY, neighborTileX, neighborTileY, (u8 *)searchRequest + 0x14, searchRequest->f18) == 0) goto next;
    candidatePathCost = currentQueueEntry->cost + (s32)r;
    if (!(neighborTileInfo.flags & 2)) goto acc;
    if (searchRequest->movementMode == 4 || searchRequest->movementMode == 3) goto acc;
    if (isb2(searchRequest->movementMode)) goto acc;
    if (searchRequest->traversalMode != 3) goto next;
acc:
    r = Battle_FindQueuedTileSearchNode(&searchQueue, queueReadIndex, neighborTileX, neighborTileY);
    if (r != 0) {
        queuedPathComparisonNode.predecessorTileX = r->predecessorTileX;
        queuedPathComparisonNode.predecessorTileY = r->predecessorTileY;
        queuedPathComparisonNode.heightAndOccupancyPenalty = r->heightAndOccupancyPenalty;
        queuedPathComparisonNode.pathCost = r->cost;
        neighborHeightForQueueComparison = Map_GetTileHeightForMovementProfile((u8 *)searchRequest + 0x14, &neighborTileInfo);
        if (Battle_ShouldReplaceTileSearchPath(&queuedPathComparisonNode, currentQueueEntry, neighborOccupied, neighborTileX, neighborTileY, candidatePathCost, &gBattleTileSearchNeighborOffsets[neighborOffsetIndex], neighborHeightForQueueComparison, Map_GetTileHeightForMovementProfile((u8 *)searchRequest + 0x14, &currentTileInfo)) == 0) goto next;
    }
    neighborHeightForGridComparison = Map_GetTileHeightForMovementProfile((u8 *)searchRequest + 0x14, &neighborTileInfo);
    if (Battle_ShouldReplaceTileSearchPath(n, currentQueueEntry, neighborOccupied, neighborTileX, neighborTileY, candidatePathCost, &gBattleTileSearchNeighborOffsets[neighborOffsetIndex], neighborHeightForGridComparison, Map_GetTileHeightForMovementProfile((u8 *)searchRequest + 0x14, &currentTileInfo)) == 0) goto next;
    n->predecessorTileX = currentQueueEntry->tileX;
    n->predecessorTileY = currentQueueEntry->tileY;
    n->pathCost = candidatePathCost;
    neighborHeightForPenalty = Map_GetTileHeightForMovementProfile((u8 *)searchRequest + 0x14, &neighborTileInfo);
    n->heightAndOccupancyPenalty = currentQueueEntry->heightAndOccupancyPenalty + abs(neighborHeightForPenalty - Map_GetTileHeightForMovementProfile((u8 *)searchRequest + 0x14, &currentTileInfo));
    if (neighborOccupied != 0) n->heightAndOccupancyPenalty += 0x40;
    if (searchQueue.tail >= 0x100) searchQueue.tail = 0;
    if (r == 0) r = &searchQueue.entries[searchQueue.tail++];
    r->cost = candidatePathCost;
    r->tileX = neighborTileX;
    r->tileY = neighborTileY;
    r->predecessorTileX = currentQueueEntry->tileX;
    r->predecessorTileY = currentQueueEntry->tileY;
    r->heightAndOccupancyPenalty = n->heightAndOccupancyPenalty;
next:
    neighborOffsetIndex++;
cond:
    if (neighborOffsetIndex < 8) goto body;
    currentQueueEntry->cost = -1;
    goto top;
}
