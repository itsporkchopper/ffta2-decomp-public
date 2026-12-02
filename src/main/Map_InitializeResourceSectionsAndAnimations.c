#include "map_texture_animation.h"
#include "types.h"

typedef struct {
    u8 p0[0x3e]; s16 minimumQuadX, minimumQuadY, maximumQuadX, maximumQuadY;
    u8 p46[0x8a];
    u8 *resourceSections[7];
    MapTextureAnimation *textureAnimationStates;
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
            MapLayerQuad *quadPrefix = &((MapLayerQuadSection *)layer->resourceSections[0])->quads[i];
            i++;
            if (quadPrefix->vertices[0].x < layer->minimumQuadX) layer->minimumQuadX = quadPrefix->vertices[0].x;
            if (quadPrefix->vertices[2].x > layer->maximumQuadX) layer->maximumQuadX = quadPrefix->vertices[2].x;
            if (quadPrefix->vertices[0].y < layer->minimumQuadY) layer->minimumQuadY = quadPrefix->vertices[0].y;
            if (quadPrefix->vertices[2].y > layer->maximumQuadY) layer->maximumQuadY = quadPrefix->vertices[2].y;
        }
c2:
        if (i < ((MapLayerQuadSection *)layer->resourceSections[0])->quadCount) goto b2;
    }
    if (layer->resourceSections[4] != 0) {
        s32 animationCount = ((MapTextureAnimationSection *)layer->resourceSections[4])->animationCount;
        MapTextureAnimation *animationState;
        MapTextureAnimationSection *animationSection;
        s32 animationStateByteCount = animationCount << 4;
        animationState = Mem_AllocFromHeap(6, animationStateByteCount >= 0 ? animationStateByteCount : -animationStateByteCount, 5, 1);
        MI_CpuFill8(animationState, 0, animationStateByteCount);
        i = 0;
        layer->textureAnimationStates = animationState;
        goto c3;
b3:
        animationSection = (MapTextureAnimationSection *)((volatile MapResourceSectionInitializationView *)layer)->resourceSections[4];
        animationState->definition = (MapTextureAnimationDefinition *)((u8 *)animationSection + animationSection->definitionOffsets[i]);
        animationState->currentFrameIndex = 0;
        animationState->firstFrameIndex = 0;
        animationState->lastFrameIndex = animationState->definition->frameCount - 1;
        animationState->frameTicksRemaining = animationState->definition->frameDurationTicks;
        animationState->stepDelayRemaining = animationState->definition->initialStepDelay;
        if ((animationState->definition->flags & MAP_TEXTURE_ANIMATION_FLAG_STARTS_RUNNING) == 0) animationState->paused = 1;
        i++;
        animationState++;
c3:
        if (i < ((MapTextureAnimationSection *)layer->resourceSections[4])->animationCount) goto b3;
    }
}
