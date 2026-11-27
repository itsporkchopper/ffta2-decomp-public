#include "types.h"
typedef struct { u8 p0[1]; u8 frameCount; u16 frameUpdateInterval; u16 initialDelayUpdates; u8 p6[6]; u32 fc; } MapTextureAnimationDefinitionPrefixView;
typedef struct { MapTextureAnimationDefinitionPrefixView *definition; u8 currentFrameIndex, firstFrameIndex, lastFrameIndex, b7; u16 frameUpdatesRemaining, delayUpdatesRemaining; u32 paused : 1; } MapTextureAnimationState;
typedef struct { u8 p0[8]; u8 animationCount; u8 p9[3]; u32 definitionOffsets[1]; } MapTextureAnimationSectionView;
typedef struct { u8 p0[8]; u16 n; u8 pad[2]; s16 xy[1]; } H1;
typedef struct { s16 firstVertexX, firstVertexY, x2, y2; } MapQuadExtentScanPrefixView;
typedef struct { s16 x0, y0, a, b; } Dummy;
typedef struct {
    u8 p0[0x3e]; s16 minimumQuadX, minimumQuadY, maximumQuadX, maximumQuadY;
    u8 p46[0x8a];
    u8 *resourceSections[7];
    MapTextureAnimationState *textureAnimationStates;
} MapResourceSectionInitializationView;
typedef struct { u8 p0[0x10]; u8 sectionsByteOffset; u8 sectionCount; } MapResourceHeaderPrefixView;
extern s32 Map_FindResourceSectionType(void *);
extern void Map_SortLayerQuadsAndRemapAnimations(void *);
extern void MI_CpuFill8(void *, s32, s32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Map_InitializeResourceSectionsAndAnimations(MapResourceSectionInitializationView *layerContext, MapResourceHeaderPrefixView *mapResource)
{
        s32 i;
    MapResourceHeaderPrefixView *resourceHeader;
    MapResourceSectionInitializationView *layer;
    u8 *sectionCursor;
        resourceHeader = mapResource;
    layer = layerContext;
    i = 0;
    sectionCursor = (u8 *)resourceHeader + resourceHeader->sectionsByteOffset;
    goto c1;
b1:
    switch (Map_FindResourceSectionType(sectionCursor)) {
    case 0: layer->resourceSections[0] = sectionCursor; break;
    case 1: layer->resourceSections[1] = sectionCursor; break;
    case 2: layer->resourceSections[2] = sectionCursor; break;
    case 3: layer->resourceSections[3] = sectionCursor; break;
    case 4: layer->resourceSections[4] = sectionCursor; break;
    case 5: layer->resourceSections[5] = sectionCursor; break;
    case 6: layer->resourceSections[6] = sectionCursor; break;
    }
    i++;
    sectionCursor += *(u32 *)(sectionCursor + 4);
c1:
    if (i < resourceHeader->sectionCount) goto b1;
    Map_SortLayerQuadsAndRemapAnimations(layer);
    layer->minimumQuadX = 0x400;
    i = 0;
    layer->maximumQuadX = i;
    layer->minimumQuadY = 0x300;
    layer->maximumQuadY = i;
    if (layer->resourceSections[0] != 0) {
        goto c2;
b2:
        {
            MapQuadExtentScanPrefixView *quadPrefix = (MapQuadExtentScanPrefixView *)(layer->resourceSections[0] + 0xc + i * 0x3c);
            i++;
            if (quadPrefix->firstVertexX < layer->minimumQuadX) layer->minimumQuadX = quadPrefix->firstVertexX;
            if (((s16 *)quadPrefix)[12] > layer->maximumQuadX) layer->maximumQuadX = ((s16 *)quadPrefix)[12];
            if (quadPrefix->firstVertexY < layer->minimumQuadY) layer->minimumQuadY = quadPrefix->firstVertexY;
            if (((s16 *)quadPrefix)[13] > layer->maximumQuadY) layer->maximumQuadY = ((s16 *)quadPrefix)[13];
        }
c2:
        if (i < *(u16 *)(layer->resourceSections[0] + 8)) goto b2;
    }
    if (layer->resourceSections[4] != 0) {
        s32 animationCount = *(u8 *)(layer->resourceSections[4] + 8);
        MapTextureAnimationState *animationState;
        u8 *animationSection;
        s32 animationStateByteCount = animationCount << 4;
        animationState = Mem_AllocFromHeap(6, animationStateByteCount >= 0 ? animationStateByteCount : -animationStateByteCount, 5, 1);
        MI_CpuFill8(animationState, 0, animationStateByteCount);
        i = 0;
        layer->textureAnimationStates = animationState;
        goto c3;
b3:
        animationSection = ((volatile MapResourceSectionInitializationView *)layer)->resourceSections[4];
        animationState->definition = (MapTextureAnimationDefinitionPrefixView *)(animationSection + *(u32 *)(animationSection + i * 4 + 0xc));
        animationState->currentFrameIndex = 0;
        animationState->firstFrameIndex = 0;
        animationState->lastFrameIndex = animationState->definition->frameCount - 1;
        animationState->frameUpdatesRemaining = animationState->definition->frameUpdateInterval;
        animationState->delayUpdatesRemaining = animationState->definition->initialDelayUpdates;
        if ((animationState->definition->fc & 1) == 0) animationState->paused = 1;
        i++;
        animationState++;
c3:
        if (i < *(u8 *)(layer->resourceSections[4] + 8)) goto b3;
    }
}
