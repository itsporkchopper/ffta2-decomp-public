#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "types.h"

typedef struct WorldMapEffectSlotAccess {
    u8 pad0[2];
    s16 transformMode;
    s32 positionX;
    s32 positionY;
    s32 verticalOffset;
    s32 effectHandle;
    s32 transformMatrix[12];
    s32 scale;
    s32 depth;
    s32 f4c;
} WorldMapEffectSlotAccess;

typedef struct {
    s16 s0;
    s16 s2;
    u8 pad4[8];
    s32 baseMapX;
    s32 baseMapY;
    s32 effectChoice;
    s32 nodeIndex;
    s8 f1c;
    s8 stateEffectCountdown;
    s8 stateEffectPhase;
    s8 stateEffectCountdownEnabled;
    WorldMapEffectSlotAccess *effectSlot;
    s32 f24;
    s32 f28;
    s32 f2c;
} AreaNodeRuntimeAccess;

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
typedef struct {
    u8 pad0[4];
    u8 baseEffectChoice;
    u8 pad5;
    u16 firstOverrideEventThreshold;
    u16 firstOverrideVariableIndex;
    u8 firstOverrideVariableValue;
    u8 firstConditionalEffectChoice;
    u16 secondOverrideEventThreshold;
    u16 secondOverrideVariableIndex;
    u8 secondOverrideVariableValue;
    u8 secondConditionalEffectChoice;
    u8 pad12[6];
} AreaNodeConditionAccess;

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

typedef struct { u8 pad[0x10]; WorldMapEffectSlotAccess *img; } H;
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } YieldCallbackAccess;

extern u8 *gWorldMap;
extern const char gWorldMapTexturePathFmt[];
extern const char gWorldMapAreaPathFmt[];
extern const s32 gWorldMapAreaFileNames[];
extern const char gWorldMapNodeGraPath[];
extern const char gWorldMapAreaTextureKey[];
extern const s32 gWorldMapNodeDepthStorage[];

extern void sprintf(void *destination, const char *formatString, ...);
extern void WorldMap_UpdateAreaEfxChoiceCache(void);
extern s32 FileEntry_Open(const char *path);
extern s32 FileEntry_GetSize(s32 fileEntry);
extern void *Mem_AllocFromHeap(s32 heapId, s32 sizeBytes, s32 c, s32 d);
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
extern WorldMapEffectSlotAccess *WorldMap_AllocateEffectSlot(void);
extern void WorldMap_BlitNodeImages(void *yieldContext, void *pixelBuffer, u32 textureWidthPixels, s32 firstNodeId, s32 lastNodeId, void *pathBuffer);
extern void *UiTexture_CreateFromPixelBuffer(void *textureDescriptor, void *pixelData, const char *resourceName, s32 d);
extern void UiTexture_AddPaletteFromMemory(void *textureResource, void *paletteData, s32 byteCount);
extern s32 UiResource_AreLoadsComplete(void);
extern s32 EventScript_GetSavedEventState(void);
extern s32 UiObj_GetPostRenderEffectDepth(s32 a);

#define GP(t, off) (*(t *)(gWorldMap + (off)))

static inline void *alloc(s32 signedSizeBytes)
{
    s32 ge;
    s32 a = signedSizeBytes;
    ge = signedSizeBytes < 0 ? 0 : (a = signedSizeBytes, 1);
    if (a < 0) {
        a = -a;
    }
    return Mem_AllocFromHeap(6, a, 3, ge);
}

static inline void *alloc2(s32 signedSizeBytes)
{
    s32 ge;
    s32 a = signedSizeBytes;
    ge = signedSizeBytes < 0 ? 0 : (a = signedSizeBytes, 1);
    return Mem_AllocFromHeap(6, a >= 0 ? a : -a, 3, ge);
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
    u8 *areaNodeRange;
    s32 r9;
    WorldMapEffectSlotAccess *effectSlot;
    NodeDepthSortEntry *depthSortEntries;
    void *areaTextureResource;
    AreaNodeConditionAccess *nodeDefinition;
    s32 nodeCount;

    sprintf(pathBuffer, gWorldMapTexturePathFmt, GP(s16, 0x100));
    WorldMap_UpdateAreaEfxChoiceCache();
    areaTextureFile = FileEntry_Open((char *)pathBuffer);
    readBytes = FileEntry_GetSize(areaTextureFile);
    areaTextureData = alloc(readBytes);
    FileEntry_StartRead(areaTextureFile, areaTextureData, readBytes);

    sprintf(pathBuffer, gWorldMapAreaPathFmt, GP(s16, 0x100), gWorldMapAreaFileNames[GP(s16, 0x100)]);
    h2 = FileEntry_Open((char *)pathBuffer);
    readBytes = FileEntry_GetSize(h2);
    GP(void *, 0xdc) = alloc(readBytes);
    FileEntry_StartRead(h2, GP(void *, 0xdc), readBytes);

    areaNodeRange = GP(u8 *, 0x13c) + SaveData_GetByteVariable(0x16) * 8;
    firstNodeId = areaNodeRange[1];
    lastNodeId = areaNodeRange[2];
    nodeImageFile = FileEntry_Open(gWorldMapNodeGraPath);
    readBytes = (lastNodeId - firstNodeId + 1) * 0x810;
    GP(void *, 0x8370) = Mem_AllocFromHeap(6, 0x600, 3, 1);
    GP(void *, 0xe0) = alloc2(readBytes);
    FileEntry_StartReadRange(nodeImageFile, GP(void *, 0xe0), firstNodeId * 0x810, readBytes);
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
    GP(u32, 0x114) = 0x3f000000;
    GP(s32, 0x8378) = 0;
    GP(void *, 0x8368) = areaTextureResource;
    Mem_Free(areaTextureData);
    k = 0;
    effectSlot = WorldMap_AllocateEffectSlot();
    GP(WorldMapEffectSlotAccess *, 0x1c4) = effectSlot;
    effectSlot->scale = 0x1000;
    effectSlot->transformMode = 1;
    effectSlot->positionX = k;
    effectSlot->positionY = k;
    effectSlot->f4c = k;
    effectSlot->depth = 0x15fd8;
    effectSlot->effectHandle = EfxCommon_CreateInstanceHandleThunk(1, &effectSlot->transformMatrix[0], &effectSlot->f4c);
    EfxCommon_StartCachedInstanceSequenceFromByteId(effectSlot->effectHandle, 1);
    areaFileWords = GP(s32 *, 0xdc);
    nodeCount = areaFileWords[0];
    nodePointTable = (WorldMapPointAccess *)(areaFileWords + 2);
    k++;
    GP(void *, 0x8360) = alloc(nodeCount * 0x30);
    GP(s32, 0x8364) = nodeCount;
    savedEventState = EventScript_GetSavedEventState();
    localNodeIndex = 0;
    idx = firstNodeId;
    do {
        nodeDefinition = (AreaNodeConditionAccess *)(GP(u8 *, 0x140) + idx * 0x18);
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
            ((WorldMapEffectSlotAccess **)(gWorldMap + 0x1c4))[k] = effectSlot;
            effectSlot->scale = 0x1000;
            effectSlot->transformMode = 1;
            effectSlot->positionX = (nodePointTable + idx - firstNodeId)->x << 12;
            effectSlot->positionY = (nodePointTable + idx - firstNodeId)->y << 12;
            effectSlot->verticalOffset = 0;
            effectSlot->depth = 0x163c0;
            effectSlot->f4c = 0;
            effectSlot->effectHandle = EfxCommon_CreateInstanceHandleThunk(effectChoice, &effectSlot->transformMatrix[0], &effectSlot->f4c);
            EfxCommon_StartCachedInstanceSequenceFromByteId(effectSlot->effectHandle, 1);
            k++;
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].s0 = 1;
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].s2 = 0;
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].baseMapX = nodePointTable[localNodeIndex].x;
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].baseMapY = nodePointTable[localNodeIndex].y;
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].f1c = 1;
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].stateEffectCountdown = 0x1e;
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].stateEffectPhase = 0;
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].effectSlot = effectSlot;
        
        } else {
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].s0 = 0;
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].s2 = 0;
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].baseMapX = nodePointTable[localNodeIndex].x;
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].baseMapY = nodePointTable[localNodeIndex].y;
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].f1c = 0;
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].stateEffectCountdown = 0;
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].stateEffectPhase = 0;
            GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].effectSlot = 0;
        }
        GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].f24 = 0x163c0;
        GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].f2c = 0x163c0;
        GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].f28 = 0x163c0;
        GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].effectChoice = effectChoice;
        GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].nodeIndex = idx;
        GP(AreaNodeRuntimeAccess *, 0x8360)[localNodeIndex].stateEffectCountdownEnabled = 1;
        localNodeIndex++;
        if (idx == lastNodeId) break;
        idx++;
    } while (1);
    effectSlot = WorldMap_AllocateEffectSlot();
    GP(WorldMapEffectSlotAccess *, 0x887c) = effectSlot;
    effectSlot->scale = 0x1000;
    effectSlot->transformMode = 2;
    effectSlot->f4c = 0;
    effectSlot->positionX = 0;
    effectSlot->positionY = 0;
    effectSlot->depth = UiObj_GetPostRenderEffectDepth(GP(s32, 0x15c));
    {
        s32 slotEffectChoice = -1;
        switch (GP(u32, 0x8398)) {
        case 0: slotEffectChoice = 0x15; break;
        case 1: slotEffectChoice = 0x16; break;
        case 2: slotEffectChoice = 0x17; break;
        case 3: slotEffectChoice = 0x18; break;
        }
        effectSlot->effectHandle = EfxCommon_CreateInstanceHandleThunk(slotEffectChoice, &effectSlot->transformMatrix[0], &effectSlot->f4c);
    }
    EfxCommon_StartCachedInstanceSequenceFromByteId(effectSlot->effectHandle, 1);
    depthSortEntries = alloc(nodeCount * 8);
    k = 0;
    goto fill_test;
fill_body: {
        depthSortEntries[k].node = &GP(AreaNodeRuntimeAccess *, 0x8360)[k];
        depthSortEntries[k].ySortKey = GP(AreaNodeRuntimeAccess *, 0x8360)[k].baseMapY;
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
        AreaNodeRuntimeAccess *node = depthSortEntries[k].node;
        node->f2c = gWorldMapNodeDepthStorage[k * 3];
        node->f28 = gWorldMapNodeDepthStorage[k * 3 + 1];
        node->f24 = gWorldMapNodeDepthStorage[k * 3 + 2];
        if (node->effectSlot != 0) {
            node->effectSlot->depth = node->f2c;
        }
    }
    k++;
depth_test:
    if (k < nodeCount) goto depth_body;
    Mem_Free(depthSortEntries);
}
