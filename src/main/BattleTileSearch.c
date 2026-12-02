#include "battle_context.h"
#include "unit.h"

typedef struct {
    u8 valid;
    u8 reserved[3];
    u32 flags;
    u32 slopeCodes;
} TileSearchTileInfoView;

typedef struct {
    u8 traversalMode;
    u8 movementMode;
    s8 riseLimit;
    s8 dropLimit;
} TileSearchMovementProfile;

typedef struct {
    s16 pathCost;
    u8 predecessorTileX;
    u8 predecessorTileY;
    u16 heightAndOccupancyPenalty;
} TileSearchGridNode;
SYSTEM_DATA_ASSERT_SIZE(TileSearchGridNode, 6);

typedef struct TileSearchRequest {
    struct TileSearchRequest *next;
    struct TileSearchRequest *prev;
    u32 reserved08;
    u32 reserved0c;
    u8 widthTiles;
    u8 heightTiles;
    u8 startTileX;
    u8 startTileY;
    TileSearchMovementProfile movementProfile;
    u32 searchFlags;
    void (*completionCallback)(struct TileSearchRequest *);
    TileSearchGridNode nodes[];
} TileSearchRequest;
SYSTEM_DATA_ASSERT_SIZE(TileSearchRequest, 0x20);

typedef struct {
    u8 tileX;
    u8 tileY;
    u8 predecessorTileX;
    u8 predecessorTileY;
    s16 cost;
    u16 heightAndOccupancyPenalty;
} TileSearchQueueEntry;

typedef struct {
    s32 tail;
    TileSearchQueueEntry entries[256];
} TileSearchQueueStorage;

typedef struct {
    s16 tileDeltaX;
    s16 tileDeltaY;
} TileSearchNeighborOffset;

typedef struct {
    TileSearchRequest *queueHead;
    u32 *workerStack;
} TileSearchQueueRuntime;

typedef struct {
    u32 valid : 1;
} TileSearchWorkerHandle;

typedef union {
    TileSearchWorkerHandle fields;
    u32 encodedHandle;
} TileSearchWorkerHandleStorage;

TileSearchWorkerHandleStorage gBattleTileSearchWorkerQueueHandleStorage;
TileSearchQueueRuntime gBattleTileSearchQueueAndWorkerStack;

extern void Battle_ProcessTileSearchRequestQueue(void);
extern void Battle_RemoveTileSearchRequestFromQueue(TileSearchRequest *request);
extern void Battle_NoopTileSearchCompletionCallback(void);
extern u32 Mem_AllocFromHeap(u32 heapId, s32 size, u32 unusedParameter, s32 fromFront);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern BOOL Map_GetTileInfo(void *tileInfo, u8 tileX, u8 tileY);
extern void *List_Remove(void *head, void *node);
extern BOOL CallbackQueue_IsHandlePending(TileSearchWorkerHandle handle);
extern void CallbackQueue_CancelHeadAndRestartWorker(TileSearchWorkerHandle handle);

void Battle_InitializeTileSearchQueueAndBuffer(void)
{
    gBattleTileSearchQueueAndWorkerStack.workerStack = (u32 *)Mem_AllocFromHeap(6, 0x1000, 4, 0);
    MI_CpuFill8((void *)gBattleTileSearchQueueAndWorkerStack.workerStack, 0xff, 0x1000);
    gBattleTileSearchQueueAndWorkerStack.queueHead = 0;
    gBattleTileSearchWorkerQueueHandleStorage.fields.valid = 0;
}

extern void Mem_Free(u32);
void Battle_ClearTileSearchQueueAndReleaseBuffer(void)
{
    TileSearchRequest *queueHead;
    goto cond;
body:
    Battle_RemoveTileSearchRequestFromQueue(queueHead);
cond:
    queueHead = gBattleTileSearchQueueAndWorkerStack.queueHead;
    if (queueHead != 0) goto body;
    if (gBattleTileSearchQueueAndWorkerStack.workerStack == 0) return;
    Mem_Free((u32)gBattleTileSearchQueueAndWorkerStack.workerStack);
    gBattleTileSearchQueueAndWorkerStack.workerStack = 0;
}

extern s32 Thread_CallWithTemporaryStack(void *callback, u32 *stackBase, u32 stackBytes, u32 arg0, u32 arg1, u32 arg2, u32 arg3);
void Battle_RunTileSearchWorker(s32 a)
{
    Thread_CallWithTemporaryStack(Battle_ProcessTileSearchRequestQueue, gBattleTileSearchQueueAndWorkerStack.workerStack, 0x1000, a, 0, 0, 0);
}

extern s32 CallbackQueue_CountPendingEntries();
extern s32 CallbackQueue_Enqueue();
void Battle_QueueTileSearchWorker(void)
{
    volatile s32 encodedHandleSpill;
    s32 encodedHandle;
    if (gBattleTileSearchQueueAndWorkerStack.queueHead == 0) return;
    if (gBattleTileSearchWorkerQueueHandleStorage.fields.valid != 0) {
        if (CallbackQueue_IsHandlePending(gBattleTileSearchWorkerQueueHandleStorage.fields) != 0) return;
    }
    gBattleTileSearchWorkerQueueHandleStorage.fields.valid = 0;
    if (CallbackQueue_CountPendingEntries(1) >= 0x20) return;
    encodedHandle = CallbackQueue_Enqueue(Battle_RunTileSearchWorker, 1, 0, Battle_NoopTileSearchCompletionCallback);
    encodedHandleSpill = encodedHandle;
    gBattleTileSearchWorkerQueueHandleStorage.encodedHandle = encodedHandle;
}

extern void Battle_QueueUnitAiScriptWorker(void);
void Battle_QueueBackgroundWorkersTask(void)
{
    Battle_QueueTileSearchWorker();
    Battle_QueueUnitAiScriptWorker();
}

void Battle_CancelTileSearchRequest(TileSearchRequest *request)
{
    if (request->searchFlags & 4) {
        if (gBattleTileSearchWorkerQueueHandleStorage.fields.valid != 0) {
            CallbackQueue_CancelHeadAndRestartWorker(gBattleTileSearchWorkerQueueHandleStorage.fields);
            gBattleTileSearchWorkerQueueHandleStorage.fields.valid = 0;
        }
    }
    Battle_RemoveTileSearchRequestFromQueue(request);
}

void Battle_RemoveTileSearchRequestFromQueue(TileSearchRequest *request)
{
    if (gBattleTileSearchQueueAndWorkerStack.queueHead == 0) return;
    gBattleTileSearchQueueAndWorkerStack.queueHead = List_Remove(gBattleTileSearchQueueAndWorkerStack.queueHead, request);
}

extern TileSearchRequest *Mem_AllocHeap6OrHeap5Tail(s32 n);
TileSearchRequest *Battle_AllocateTileSearchRequest(s32 widthTiles, s32 heightTiles)
{
    /* The original allocation includes two bytes after the grid. */
    TileSearchRequest *request = Mem_AllocHeap6OrHeap5Tail((widthTiles * heightTiles - 1) * 6 + 0x28);
    request->startTileX = 0;
    request->startTileY = 0;
    request->next = 0;
    request->prev = 0;
    request->reserved0c = 0;
    request->reserved08 = 0;
    request->widthTiles = widthTiles;
    request->heightTiles = heightTiles;
    request->searchFlags = 0;
    request->completionCallback = 0;
    MI_CpuFill8(&request->movementProfile, 0, 4);
    return request;
}

extern u32 Unit_GetProperty(Unit *unit, s32 propertyId);
extern void BattleSlot_UpdateDerivedProperties(struct BattleSlot *slot);
extern s32 Unit_GetBattleSlotProperty();
extern void MI_CpuCopy8();
static inline BOOL chk(s32 unit) { return (Unit_GetProperty((Unit *)unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
void Battle_InitializeTileSearchRequestFromUnit(TileSearchRequest *request, s32 unit)
{
    BattleSlot_UpdateDerivedProperties((struct BattleSlot *)Unit_GetProperty((Unit *)unit, 1));
    MI_CpuCopy8(Unit_GetBattleSlotProperty(unit, 0x45), &request->movementProfile, 4);
    request->searchFlags = 0;
    request->startTileX = Unit_GetBattleSlotProperty(unit, 0x2e);
    request->startTileY = Unit_GetBattleSlotProperty(unit, 0x2f);
    MI_CpuFill8(request->nodes, 0xff, (s32)(request->widthTiles * request->heightTiles) * 6);
    request->searchFlags |= chk(unit) ? 2 : 0;
}

void Battle_EnqueueTileSearchRequest(TileSearchRequest *request)
{
    TileSearchRequest *tail;
    TileSearchRequest *next;
    if (gBattleTileSearchQueueAndWorkerStack.queueHead == 0) {
        gBattleTileSearchQueueAndWorkerStack.queueHead = request;
        return;
    }
    tail = gBattleTileSearchQueueAndWorkerStack.queueHead;
    goto cond;
body:
    tail = next;
cond:
    next = tail->next;
    if (next != 0) goto body;
    tail->next = request;
    request->prev = tail;
}

#pragma opt_propagation off
BOOL Battle_IsTileSearchRequestQueued(TileSearchRequest *request)
{
    TileSearchRequest *queuedRequest;
    if (request == 0) {
        BOOL r;
        return gBattleTileSearchQueueAndWorkerStack.queueHead == 0 ? 0 : (r = 0, 1);
    }
    queuedRequest = gBattleTileSearchQueueAndWorkerStack.queueHead;
    goto cond;
body:
    if (queuedRequest == request) return 1;
    queuedRequest = queuedRequest->next;
cond:
    if (queuedRequest != 0) goto body;
    return 0;
}
#pragma opt_propagation reset

void Battle_NoopTileSearchCompletionCallback(void)
{
}

TileSearchGridNode *Battle_GetTileSearchNode(TileSearchRequest *request, s32 tileX, s32 tileY)
{
    return &request->nodes[tileY * request->widthTiles + tileX];
}

s32 Battle_GetTileSearchDropLimit(TileSearchMovementProfile *movementProfile)
{
    u32 movementMode = movementProfile->movementMode;
    s32 dropLimit = movementProfile->dropLimit;
    if (movementMode == 5) dropLimit = 0xff;
    return dropLimit;
}

extern s32 abs();
BOOL Battle_IsTileSearchHeightStepAllowed(TileSearchMovementProfile *movementProfile, s32 sourceHeight, s32 destinationHeight)
{
    s8 heightStep;
    s8 absoluteHeightLimit;
    BOOL allowed;
    if (movementProfile->movementMode == 5) return 1;
    heightStep = (s8)(destinationHeight / 16) - (s8)(sourceHeight / 16);
    if (heightStep < 0) {
        absoluteHeightLimit = abs(movementProfile->dropLimit);
        if (abs(heightStep) > absoluteHeightLimit) allowed = 0; else allowed = 1;
    } else {
        absoluteHeightLimit = abs(movementProfile->riseLimit);
        if (abs(heightStep) > absoluteHeightLimit) allowed = 0; else allowed = 1;
    }
    return allowed;
}

extern BattleContext *Battle_GetContext(void);
extern u32 UnitActor_FindUnitAtTile(void *actorManager, u32 tileX, u32 tileY);
extern BOOL Unit_UsesThreeByThreeFootprint(u32 unit);
extern s32 Unit_IsKoStatusClear();
extern s32 Map_GetTileHeightForMovementProfile();
extern s32 Map_GetTileSurfaceConnectionFlags();
static inline BOOL is2(TileSearchMovementProfile *movementProfile) { return ((volatile TileSearchMovementProfile *)movementProfile)->movementMode == 2; }
static inline BOOL bit(void *unit, s32 propertyMask) { return (Unit_GetProperty(unit, 8) & propertyMask) != 0; }
BOOL Battle_CanTraverseTileSearchStep(TileSearchTileInfoView *destinationTileInfo, TileSearchTileInfoView *sourceTileInfo, s32 sourceTileX, s32 sourceTileY, s32 destinationTileX, s32 destinationTileY, TileSearchMovementProfile *movementProfile, u32 searchFlags)
{
    s32 deltaX, deltaY;
    s32 destinationHeight, sourceHeight, sm, k, mx, my, surfaceConnectionFlags;
    s32 h;
    s32 midpointOccupyingUnit;
    s32 q1, q2;
    TileSearchTileInfoView midpointTileInfo;
    if (destinationTileInfo->valid == 0) return 0;
    switch (movementProfile->traversalMode) {
    case 0:
    case 1:
        if (destinationTileInfo->flags & 0x2000000d) return 0;
        if (destinationTileInfo->flags & 0x10) {
            if (movementProfile->movementMode != 4 && movementProfile->movementMode != 3) return 0;
        }
        if (destinationTileInfo->flags & 0x200) {
            if (movementProfile->movementMode != 4) return 0;
        }
        h = UnitActor_FindUnitAtTile((u8 *)&Battle_GetContext()->actorManager, (u8)destinationTileX, (u8)destinationTileY);
        if (h != 0) {
            if (Unit_UsesThreeByThreeFootprint(h) != 0) return 0;
            if (bit(h, 0x20)) return 0;
            q1 = bit(h, 1) ? 1 : 0;
            q2 = (searchFlags & 2) ? 1 : 0;
            if (q2 != q1) {
                if (Unit_IsKoStatusClear(h) != 0) return 0;
            }
        }
        deltaX = destinationTileX - sourceTileX;
        deltaY = destinationTileY - sourceTileY;
        destinationHeight = Map_GetTileHeightForMovementProfile(movementProfile, destinationTileInfo);
        sourceHeight = Map_GetTileHeightForMovementProfile(movementProfile, sourceTileInfo);
        if (abs(deltaX) <= 1 && abs(deltaY) <= 1) {
            if (Battle_IsTileSearchHeightStepAllowed(movementProfile, sourceHeight, destinationHeight) != 0) goto one;
            surfaceConnectionFlags = Map_GetTileSurfaceConnectionFlags(destinationTileInfo, sourceTileInfo, (s8)deltaX, (s8)deltaY);
            if ((surfaceConnectionFlags & ~0xc000) == 0) return 0;
            if (!is2(movementProfile)) goto one;
            q1 = (surfaceConnectionFlags & ~0x8000) != 0 ? 1 : 0;
            q2 = (surfaceConnectionFlags & ~0x4000) != 0 ? 1 : 0;
            if (q2 == q1) goto one;
            return 0;
        }
        if ((u32)destinationHeight > (u32)sourceHeight) return 0;
        k = Battle_GetTileSearchDropLimit(movementProfile) << 4;
        if ((u32)k < (u32)abs(sourceHeight - destinationHeight)) return 0;
        sourceTileX += deltaX >> 1;
        k = sourceTileY + (deltaY >> 1);
        Map_GetTileInfo(&midpointTileInfo, sourceTileX, k);
        if (midpointTileInfo.valid == 0) return 0;
        if (midpointTileInfo.flags & 8) return 0;
        h = Map_GetTileHeightForMovementProfile(movementProfile, &midpointTileInfo);
        if ((u32)h > (u32)sourceHeight) return 0;
        midpointOccupyingUnit = UnitActor_FindUnitAtTile((u8 *)&Battle_GetContext()->actorManager, (u8)sourceTileX, (u8)k);
        if (midpointOccupyingUnit != 0) {
            if (Unit_UsesThreeByThreeFootprint(midpointOccupyingUnit) != 0) return 0;
            q1 = bit(midpointOccupyingUnit, 1) ? 1 : 0;
            q2 = (searchFlags & 2) ? 1 : 0;
            if (q2 != q1) goto c08;
            if (!bit(midpointOccupyingUnit, 0x20)) goto one;
c08:
            if ((u32)(h + 0x40) > (u32)sourceHeight) return 0;
        }
one:
        return 1;
    case 2:
        if (destinationTileInfo->flags & 8) return 0;
        h = UnitActor_FindUnitAtTile((u8 *)&Battle_GetContext()->actorManager, (u8)destinationTileX, (u8)destinationTileY);
        if (h != 0) {
            if (Unit_UsesThreeByThreeFootprint(h) != 0) return 0;
        }
        return 1;
    case 3:
        return 1;
    default:
        return 0;
    }
}

TileSearchQueueEntry *Battle_FindQueuedTileSearchNode(TileSearchQueueStorage *queue, s32 queueIndex, s32 tileX, s32 tileY)
{
    s32 entriesScanned = 0;
    TileSearchQueueEntry *entry;
    goto cond;
body:
    if (queueIndex >= 0x100) queueIndex = 0;
    entry = &queue->entries[queueIndex];
    if (entry->cost == 0xffff) goto fail;
    if (entry->tileX == tileX && entry->tileY == tileY) return entry;
    queueIndex++;
    entriesScanned++;
cond:
    if (entriesScanned < 0x100) goto body;
fail:
    return 0;
}

#pragma opt_lifetimes off
BOOL Battle_ShouldReplaceTileSearchPath(TileSearchGridNode *existingPath, TileSearchQueueEntry *currentQueueEntry, s32 destinationOccupied, s32 destinationTileX, s32 destinationTileY, s32 candidatePathCost, const TileSearchNeighborOffset *neighborOffset, s32 destinationHeight, s32 sourceHeight)
{
    s32 h;
    const TileSearchNeighborOffset *p;
    s32 absOffsetTileDeltaX;
    s32 candidateStepLength;
    s32 candidatePenalty;
    h = (u16)existingPath->pathCost;
    p = neighborOffset;
    if (h == 0xffff) goto one;
    if (candidatePathCost > h) return 0;
    if (candidatePathCost != h) goto one;
    h = abs(destinationTileX - existingPath->predecessorTileX);
    h += abs(destinationTileY - existingPath->predecessorTileY);
    absOffsetTileDeltaX = abs(p->tileDeltaX);
    candidateStepLength = absOffsetTileDeltaX + abs(p->tileDeltaY);
    if (h < candidateStepLength) return 0;
    if (h != candidateStepLength) goto one;
    h = existingPath->heightAndOccupancyPenalty;
    candidatePenalty = currentQueueEntry->heightAndOccupancyPenalty + abs(destinationHeight - sourceHeight);
    if (destinationOccupied != 0) candidatePenalty += 0x40;
    if (h <= candidatePenalty) return 0;
one:
    return 1;
}
#pragma opt_lifetimes reset

const TileSearchNeighborOffset gBattleTileSearchNeighborOffsets[8] = {
    {0, 1},
    {-1, 0},
    {0, -1},
    {1, 0},
    {0, 2},
    {-2, 0},
    {0, -2},
    {2, 0},
};
extern s32 Unit_FindAtTile(u8, u8);
#pragma opt_strength_reduction off
static inline BOOL isb2(u8 movementMode) { return movementMode == 2; }
#pragma opt_propagation off
void Battle_BuildTileSearchCostGrid(TileSearchRequest *searchRequest)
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
    if (searchRequest->searchFlags & 1) return;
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
    if (searchRequest->movementProfile.traversalMode != 2 && searchRequest->movementProfile.traversalMode != 3) goto okm;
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
    if (Battle_CanTraverseTileSearchStep(&neighborTileInfo, &currentTileInfo, currentQueueEntry->tileX, currentQueueEntry->tileY, neighborTileX, neighborTileY, &searchRequest->movementProfile, searchRequest->searchFlags) == 0) goto next;
    candidatePathCost = currentQueueEntry->cost + (s32)r;
    if (!(neighborTileInfo.flags & 2)) goto acc;
    if (searchRequest->movementProfile.movementMode == 4 || searchRequest->movementProfile.movementMode == 3) goto acc;
    if (isb2(searchRequest->movementProfile.movementMode)) goto acc;
    if (searchRequest->movementProfile.traversalMode != 3) goto next;
acc:
    r = Battle_FindQueuedTileSearchNode(&searchQueue, queueReadIndex, neighborTileX, neighborTileY);
    if (r != 0) {
        queuedPathComparisonNode.predecessorTileX = r->predecessorTileX;
        queuedPathComparisonNode.predecessorTileY = r->predecessorTileY;
        queuedPathComparisonNode.heightAndOccupancyPenalty = r->heightAndOccupancyPenalty;
        queuedPathComparisonNode.pathCost = r->cost;
        neighborHeightForQueueComparison = Map_GetTileHeightForMovementProfile(&searchRequest->movementProfile, &neighborTileInfo);
        if (Battle_ShouldReplaceTileSearchPath(&queuedPathComparisonNode, currentQueueEntry, neighborOccupied, neighborTileX, neighborTileY, candidatePathCost, &gBattleTileSearchNeighborOffsets[neighborOffsetIndex], neighborHeightForQueueComparison, Map_GetTileHeightForMovementProfile(&searchRequest->movementProfile, &currentTileInfo)) == 0) goto next;
    }
    neighborHeightForGridComparison = Map_GetTileHeightForMovementProfile(&searchRequest->movementProfile, &neighborTileInfo);
    if (Battle_ShouldReplaceTileSearchPath(n, currentQueueEntry, neighborOccupied, neighborTileX, neighborTileY, candidatePathCost, &gBattleTileSearchNeighborOffsets[neighborOffsetIndex], neighborHeightForGridComparison, Map_GetTileHeightForMovementProfile(&searchRequest->movementProfile, &currentTileInfo)) == 0) goto next;
    n->predecessorTileX = currentQueueEntry->tileX;
    n->predecessorTileY = currentQueueEntry->tileY;
    n->pathCost = candidatePathCost;
    neighborHeightForPenalty = Map_GetTileHeightForMovementProfile(&searchRequest->movementProfile, &neighborTileInfo);
    n->heightAndOccupancyPenalty = currentQueueEntry->heightAndOccupancyPenalty + abs(neighborHeightForPenalty - Map_GetTileHeightForMovementProfile(&searchRequest->movementProfile, &currentTileInfo));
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
#pragma opt_strength_reduction reset
#pragma opt_propagation reset

void Battle_ProcessTileSearchRequestQueue(void)
{
    goto cond;
body:
    gBattleTileSearchQueueAndWorkerStack.queueHead->searchFlags |= 4;
    Battle_BuildTileSearchCostGrid(gBattleTileSearchQueueAndWorkerStack.queueHead);
    gBattleTileSearchQueueAndWorkerStack.queueHead->searchFlags |= 1;
    gBattleTileSearchQueueAndWorkerStack.queueHead->searchFlags &= ~4;
    if (gBattleTileSearchQueueAndWorkerStack.queueHead->completionCallback != 0) gBattleTileSearchQueueAndWorkerStack.queueHead->completionCallback(gBattleTileSearchQueueAndWorkerStack.queueHead);
    Battle_RemoveTileSearchRequestFromQueue(gBattleTileSearchQueueAndWorkerStack.queueHead);
cond:
    if (gBattleTileSearchQueueAndWorkerStack.queueHead != 0) goto body;
}
