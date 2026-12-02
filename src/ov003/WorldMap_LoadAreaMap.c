#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "world_map_state.h"


typedef struct {
    s16 widthPixels;
    s16 heightPixels;
    s8 textureFormat;
    u8 pad5;
    s16 paletteByteCount;
    s32 paletteByteOffset;
    u8 padc[4];
    u8 pixelDataPrefix[1];
} AreaTextureFileAccess;
typedef struct {
    u16 a;
    u16 widthPixels;
    u16 heightPixels;
    s8 textureFormat;
    u8 e;
} TextureCreateDescriptorAccess;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[6];
    u8 fb;
    u16 f6;
} Dummy;
typedef struct { void *node; s32 ySortKey; } NodeDepthSortEntry;
typedef struct { s16 x, y; } WorldMapPointAccess;

typedef struct {
    u8 pad0[0xdc];
    s32 *cnt;
    s32 e0;
    u8 pad1[0x13c - 0xe4];
    u8 *t13c;
    u8 *t140;
} G0;

typedef struct { u8 pad[0x10]; WorldMapEffectSlot *img; } H;
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } YieldCallbackAccess;

extern WorldMapState *gWorldMap;
extern const char gWorldMapTexturePathFmt[];
extern const char gWorldMapAreaPathFmt[];
extern const char *gWorldMapAreaFileNames[];
extern const char gWorldMapNodeGraPath[];
extern const char gWorldMapAreaTextureKey[];
extern const s32 gWorldMapNodeDepthStorage[];

extern void sprintf(void *destination, const char *formatString, ...);
extern void WorldMap_UpdateAreaEfxChoiceCache(void);
extern s32 FileEntry_Open(const char *path);
extern s32 FileEntry_GetSize(s32 fileEntry);
extern void *Mem_AllocFromHeap(s32 heapId, s32 sizeBytes, s32 unusedParameter, s32 fromFront);
extern void FileEntry_StartRead(s32 fileEntry, void *destination, s32 byteCount);
extern void FileEntry_StartReadRange(s32 fileEntry, void *destination, s32 fileOffsetBytes, s32 byteCount);
extern void FileEntry_Close(s32 fileEntry);
extern void Mem_Free(void *allocation);
extern s32 FileEntry_AreAllDone(void);
extern s32 SaveData_GetByteVariable(u16 variableIndex);
extern s32 SaveData_GetFlag(u16 flagIndex);
extern void SaveData_SetFlag(u16 flagIndex, s32 flagValue);
extern void SaveData_SetByteVariable(u16 variableIndex, s32 value);
extern s32 EfxCommon_CreateInstanceHandleThunk(u8 sequenceResourceIndex, void *drawTransformMatrixAddress, void *spriteAlphaMultiplierAddress);
extern void EfxCommon_StartCachedInstanceSequenceFromByteId(s32 instanceHandle, s32 sequenceId);
extern WorldMapEffectSlot *WorldMap_AllocateEffectSlot(void);
extern void WorldMap_BlitNodeImages(void *yieldContext, void *pixelBuffer, u32 textureWidthPixels, s32 firstNodeId, s32 lastNodeId, void *pathBuffer);
extern void *UiTexture_CreateFromPixelBuffer(void *textureDescriptor, void *pixelData, const char *resourceName, s32 d);
extern void UiTexture_AddPaletteFromMemory(void *textureResource, void *paletteData, s32 byteCount);
extern s32 UiResource_AreLoadsComplete(void);
extern s32 EventScript_GetSavedEventState(void);
extern s32 UiObj_GetPostRenderEffectDepth(s32 object);


static inline void *alloc(s32 signedSizeBytes)
{
    s32 allocateFromFront;
    s32 byteCount = signedSizeBytes;
    allocateFromFront = signedSizeBytes < 0 ? 0 : (byteCount = signedSizeBytes, 1);
    if (byteCount < 0) {
        byteCount = -byteCount;
    }
    return Mem_AllocFromHeap(6, byteCount, 3, allocateFromFront);
}

static inline void *alloc2(s32 signedSizeBytes)
{
    s32 allocateFromFront;
    s32 byteCount = signedSizeBytes;
    allocateFromFront = signedSizeBytes < 0 ? 0 : (byteCount = signedSizeBytes, 1);
    return Mem_AllocFromHeap(6, byteCount >= 0 ? byteCount : -byteCount, 3, allocateFromFront);
}

void WorldMap_LoadAreaMap(YieldCallbackAccess *yieldContext)
{
    u8 pathBuffer[0x30];
    TextureCreateDescriptorAccess textureDescriptor;
    s32 i, k;
    s32 areaTextureFile, h2, nodeImageFile;
    AreaTextureFileAccess *areaTextureData;
    u8 *pixels;
    s32 firstNodeId, lastNodeId, idx, localNodeIndex;
    s32 effectChoice;
    s32 savedEventState;
    s32 *areaFileWords;
    WorldMapPointAccess *nodePointTable;
    s32 readBytes;
    WorldMapAreaNodeRange *areaNodeRange;
    s32 r9;
    WorldMapEffectSlot *effectSlot;
    NodeDepthSortEntry *depthSortEntries;
    void *areaTextureResource;
    WorldMapNodeDefinition *nodeDefinition;
    s32 nodeCount;

    sprintf(pathBuffer, gWorldMapTexturePathFmt, gWorldMap->cursorAreaId);
    WorldMap_UpdateAreaEfxChoiceCache();
    areaTextureFile = FileEntry_Open((char *)pathBuffer);
    readBytes = FileEntry_GetSize(areaTextureFile);
    areaTextureData = alloc(readBytes);
    FileEntry_StartRead(areaTextureFile, areaTextureData, readBytes);

    sprintf(pathBuffer, gWorldMapAreaPathFmt, gWorldMap->cursorAreaId, gWorldMapAreaFileNames[gWorldMap->cursorAreaId]);
    h2 = FileEntry_Open((char *)pathBuffer);
    readBytes = FileEntry_GetSize(h2);
    gWorldMap->areaMapData = alloc(readBytes);
    FileEntry_StartRead(h2, gWorldMap->areaMapData, readBytes);

    areaNodeRange = &gWorldMap->areaNodeRanges[SaveData_GetByteVariable(0x16)];
    firstNodeId = areaNodeRange->firstNodeId;
    lastNodeId = areaNodeRange->lastNodeId;
    nodeImageFile = FileEntry_Open(gWorldMapNodeGraPath);
    readBytes = (lastNodeId - firstNodeId + 1) * 0x810;
    gWorldMap->nodeGraPixelBuffer = Mem_AllocFromHeap(6, 0x600, 3, 1);
    gWorldMap->nodeGraRecords = alloc2(readBytes);
    FileEntry_StartReadRange(nodeImageFile, gWorldMap->nodeGraRecords, firstNodeId * 0x810, readBytes);
    file_wait:
    if (FileEntry_AreAllDone() == 0) {
        yieldContext->yieldCallback(1);
        goto file_wait;
    }
    FileEntry_Close(areaTextureFile);
    FileEntry_Close(h2);
    FileEntry_Close(nodeImageFile);

    textureDescriptor.a = 0;
    textureDescriptor.widthPixels = areaTextureData->widthPixels;
    textureDescriptor.heightPixels = areaTextureData->heightPixels;
    pixels = areaTextureData->pixelDataPrefix;
    textureDescriptor.textureFormat = areaTextureData->textureFormat;
    textureDescriptor.e = 1;
    WorldMap_BlitNodeImages(yieldContext, pixels, textureDescriptor.widthPixels, firstNodeId, lastNodeId, pathBuffer);
    h2 = areaTextureData->paletteByteOffset;
    areaTextureResource = UiTexture_CreateFromPixelBuffer(&textureDescriptor, pixels, gWorldMapAreaTextureKey, 1);
    UiTexture_AddPaletteFromMemory(areaTextureResource, pixels + h2, areaTextureData->paletteByteCount);
    texture_wait:
    if (UiResource_AreLoadsComplete() == 0) {
        yieldContext->yieldCallback(1);
        goto texture_wait;
    }
    gWorldMap->areaTextureScale = 0.5f;
    gWorldMap->areaViewOpacity = 0;
    gWorldMap->areaTexture = (u32)areaTextureResource;
    Mem_Free(areaTextureData);
    k = 0;
    effectSlot = WorldMap_AllocateEffectSlot();
    gWorldMap->areaEffectSlots[0] = effectSlot;
    effectSlot->scale = 0x1000;
    effectSlot->transformMode = 1;
    effectSlot->positionX = k;
    effectSlot->positionY = k;
    effectSlot->spriteAlphaMultiplier = k;
    effectSlot->depth = 0x15fd8;
    effectSlot->effectHandle = EfxCommon_CreateInstanceHandleThunk(1, &effectSlot->transformMatrix[0], &effectSlot->spriteAlphaMultiplier);
    EfxCommon_StartCachedInstanceSequenceFromByteId(effectSlot->effectHandle, 1);
    areaFileWords = ((s32 *)gWorldMap->areaMapData);
    nodeCount = areaFileWords[0];
    nodePointTable = (WorldMapPointAccess *)(areaFileWords + 2);
    k++;
    gWorldMap->nodeEntries = alloc(nodeCount * 0x30);
    gWorldMap->nodeCount = nodeCount;
    savedEventState = EventScript_GetSavedEventState();
    localNodeIndex = 0;
    idx = firstNodeId;
    do {
        nodeDefinition = (WorldMapNodeDefinition *)((u8 *)gWorldMap->nodeDefinitions + idx * 0x18);
        effectChoice = nodeDefinition->baseEffectChoice;
        if (nodeDefinition->firstConditionalEffectChoice != 0) {
            if (nodeDefinition->firstOverrideEventThreshold != 0) {
                if (nodeDefinition->firstOverrideEventThreshold <= savedEventState) {
                    effectChoice = nodeDefinition->firstConditionalEffectChoice;
                }
            }
            if (nodeDefinition->firstOverrideVariableIndex != 0) {
                if (nodeDefinition->firstOverrideVariableValue == SaveData_GetByteVariable(nodeDefinition->firstOverrideVariableIndex)) {
                    effectChoice = nodeDefinition->firstConditionalEffectChoice;
                }
            }
        }
        if (nodeDefinition->secondConditionalEffectChoice != 0) {
            if (nodeDefinition->secondOverrideEventThreshold != 0) {
                if (nodeDefinition->secondOverrideEventThreshold <= savedEventState) {
                    effectChoice = nodeDefinition->secondConditionalEffectChoice;
                }
            }
            if (nodeDefinition->secondOverrideVariableIndex != 0) {
                if (nodeDefinition->secondOverrideVariableValue == SaveData_GetByteVariable(nodeDefinition->secondOverrideVariableIndex)) {
                    effectChoice = nodeDefinition->secondConditionalEffectChoice;
                }
            }
        }
        if (effectChoice != 0) {
            if (effectChoice == 9) goto node_nine;
            if (effectChoice != 0xa && effectChoice != 0xb) goto node_create;
            {
                s32 savedChoice = SaveData_GetByteVariable(idx + 0xe4);
                if (savedChoice == 9) {
                    effectChoice = savedChoice;
                    goto node_create;
                }
                SaveData_SetByteVariable(idx + 0xe4, (u8)effectChoice);
                goto node_create;
            }
node_nine:
            {
                s32 priorEffectChoice = SaveData_GetByteVariable(idx + 0xe4);
                if (priorEffectChoice != 0 && priorEffectChoice != effectChoice) {
                    SaveData_SetFlag(idx + 0x58d, 1);
                    effectChoice = priorEffectChoice;
                }
            }
node_create:
            effectSlot = WorldMap_AllocateEffectSlot();
            gWorldMap->areaEffectSlots[k] = effectSlot;
            effectSlot->scale = 0x1000;
            effectSlot->transformMode = 1;
            effectSlot->positionX = (nodePointTable + idx - firstNodeId)->x << 12;
            effectSlot->positionY = (nodePointTable + idx - firstNodeId)->y << 12;
            effectSlot->verticalOffset = 0;
            effectSlot->depth = 0x163c0;
            effectSlot->spriteAlphaMultiplier = 0;
            effectSlot->effectHandle = EfxCommon_CreateInstanceHandleThunk(effectChoice, &effectSlot->transformMatrix[0], &effectSlot->spriteAlphaMultiplier);
            EfxCommon_StartCachedInstanceSequenceFromByteId(effectSlot->effectHandle, 1);
            k++;
            gWorldMap->nodeEntries[localNodeIndex].hasEffect = 1;
            gWorldMap->nodeEntries[localNodeIndex].removalState = 0;
            gWorldMap->nodeEntries[localNodeIndex].baseMapX = nodePointTable[localNodeIndex].x;
            gWorldMap->nodeEntries[localNodeIndex].baseMapY = nodePointTable[localNodeIndex].y;
            gWorldMap->nodeEntries[localNodeIndex].unk_1c = 1;
            gWorldMap->nodeEntries[localNodeIndex].stateEffectCountdown = 0x1e;
            gWorldMap->nodeEntries[localNodeIndex].stateEffectPhase = 0;
            gWorldMap->nodeEntries[localNodeIndex].effectSlot = effectSlot;
        
        } else {
            gWorldMap->nodeEntries[localNodeIndex].hasEffect = 0;
            gWorldMap->nodeEntries[localNodeIndex].removalState = 0;
            gWorldMap->nodeEntries[localNodeIndex].baseMapX = nodePointTable[localNodeIndex].x;
            gWorldMap->nodeEntries[localNodeIndex].baseMapY = nodePointTable[localNodeIndex].y;
            gWorldMap->nodeEntries[localNodeIndex].unk_1c = 0;
            gWorldMap->nodeEntries[localNodeIndex].stateEffectCountdown = 0;
            gWorldMap->nodeEntries[localNodeIndex].stateEffectPhase = 0;
            gWorldMap->nodeEntries[localNodeIndex].effectSlot = 0;
        }
        gWorldMap->nodeEntries[localNodeIndex].depth = 0x163c0;
        gWorldMap->nodeEntries[localNodeIndex].effectDepth = 0x163c0;
        gWorldMap->nodeEntries[localNodeIndex].unk_28 = 0x163c0;
        gWorldMap->nodeEntries[localNodeIndex].effectChoice = effectChoice;
        gWorldMap->nodeEntries[localNodeIndex].nodeIndex = idx;
        gWorldMap->nodeEntries[localNodeIndex].stateEffectCountdownEnabled = 1;
        localNodeIndex++;
        if (idx == lastNodeId) break;
        idx++;
    } while (1);
    effectSlot = WorldMap_AllocateEffectSlot();
    gWorldMap->areaViewEffectSlot = effectSlot;
    effectSlot->scale = 0x1000;
    effectSlot->transformMode = 2;
    effectSlot->spriteAlphaMultiplier = 0;
    effectSlot->positionX = 0;
    effectSlot->positionY = 0;
    effectSlot->depth = UiObj_GetPostRenderEffectDepth(((s32)gWorldMap->layoutFWindow));
    {
        s32 slotEffectChoice = -1;
        switch (((u32)gWorldMap->areaEfxChoice)) {
        case 0: slotEffectChoice = 0x15; break;
        case 1: slotEffectChoice = 0x16; break;
        case 2: slotEffectChoice = 0x17; break;
        case 3: slotEffectChoice = 0x18; break;
        }
        effectSlot->effectHandle = EfxCommon_CreateInstanceHandleThunk(slotEffectChoice, &effectSlot->transformMatrix[0], &effectSlot->spriteAlphaMultiplier);
    }
    EfxCommon_StartCachedInstanceSequenceFromByteId(effectSlot->effectHandle, 1);
    depthSortEntries = alloc(nodeCount * 8);
    k = 0;
    goto fill_test;
fill_body: {
        depthSortEntries[k].node = &gWorldMap->nodeEntries[k];
        depthSortEntries[k].ySortKey = gWorldMap->nodeEntries[k].baseMapY;
    }
    k++;
fill_test:
    if (k < nodeCount) goto fill_body;
    idx = 0;
    goto sort_outer_test;
sort_outer_body:
    k = idx + 1;
    goto sort_inner_test;
sort_inner_body: {
            if (depthSortEntries[idx].ySortKey > depthSortEntries[k].ySortKey) {
                void *swappedNode = depthSortEntries[k].node;
                s32 swappedKey = depthSortEntries[k].ySortKey;
                depthSortEntries[k].ySortKey = depthSortEntries[idx].ySortKey;
                depthSortEntries[k].node = depthSortEntries[idx].node;
                depthSortEntries[idx].ySortKey = swappedKey;
                depthSortEntries[idx].node = swappedNode;
            }
        }
    k++;
sort_inner_test:
    if (k < nodeCount) goto sort_inner_body;
    idx++;
sort_outer_test:
    if (idx < nodeCount) goto sort_outer_body;
    k = 0;
    goto depth_test;
depth_body: {
        WorldMapNodeEntry *node = depthSortEntries[k].node;
        node->effectDepth = gWorldMapNodeDepthStorage[k * 3];
        node->unk_28 = gWorldMapNodeDepthStorage[k * 3 + 1];
        node->depth = gWorldMapNodeDepthStorage[k * 3 + 2];
        if (node->effectSlot != 0) {
            node->effectSlot->depth = node->effectDepth;
        }
    }
    k++;
depth_test:
    if (k < nodeCount) goto depth_body;
    Mem_Free(depthSortEntries);
}

/* The matched storage includes a final two-word fragment. */
const s32 gWorldMapNodeDepthStorage[] = {
    121072, 120072, 119072,
    118072, 117072, 116072,
    115072, 114072, 113072,
    112072, 111072, 110072,
    109072, 108072, 107072,
    106072, 105072, 104072,
    103072, 102072, 101072,
    100072, 99072, 98072,
    97072, 96072, 95072,
    94072, 93072, 92072,
    91072, 90072, 1182793728,
    12288, 12288, 2,
    8192, 2147483647,
};
typedef char WorldMapNodeDepthStorageSizeCheck[(sizeof(gWorldMapNodeDepthStorage) == 0x98) ? 1 : -1];

extern const char gWorldMapArea00FileSuffix[];
extern const char gWorldMapArea01FileSuffix[];
extern const char gWorldMapArea02FileSuffix[];
extern const char gWorldMapArea03FileSuffix[];
extern const char gWorldMapArea04FileSuffix[];
extern const char gWorldMapArea05FileSuffix[];
extern const char gWorldMapArea06FileSuffix[];
extern const char gWorldMapArea07FileSuffix[];
extern const char gWorldMapArea08FileSuffix[];
extern const char gWorldMapArea09FileSuffix[];
extern const char gWorldMapArea10FileSuffix[];
extern const char gWorldMapArea11FileSuffix[];
extern const char gWorldMapArea12FileSuffix[];
extern const char gWorldMapArea13FileSuffix[];
extern const char gWorldMapArea14FileSuffix[];
extern const char gWorldMapArea15FileSuffix[];
extern const char gWorldMapArea16FileSuffix[];
extern const char gWorldMapArea17FileSuffix[];
extern const char gWorldMapArea18FileSuffix[];
extern const char gWorldMapArea19FileSuffix[];
extern const char gWorldMapArea20FileSuffix[];

const char *gWorldMapAreaFileNames[] = {
    gWorldMapArea00FileSuffix,
    gWorldMapArea01FileSuffix,
    gWorldMapArea02FileSuffix,
    gWorldMapArea03FileSuffix,
    gWorldMapArea04FileSuffix,
    gWorldMapArea05FileSuffix,
    gWorldMapArea06FileSuffix,
    gWorldMapArea07FileSuffix,
    gWorldMapArea08FileSuffix,
    gWorldMapArea09FileSuffix,
    gWorldMapArea10FileSuffix,
    gWorldMapArea11FileSuffix,
    gWorldMapArea12FileSuffix,
    gWorldMapArea13FileSuffix,
    gWorldMapArea14FileSuffix,
    gWorldMapArea15FileSuffix,
    gWorldMapArea16FileSuffix,
    gWorldMapArea17FileSuffix,
    gWorldMapArea18FileSuffix,
    gWorldMapArea19FileSuffix,
    gWorldMapArea20FileSuffix,
};
