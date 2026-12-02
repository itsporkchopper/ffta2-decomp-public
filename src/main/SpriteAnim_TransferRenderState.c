#include "sprite_resource.h"

extern void SpriteResource_FreeGraphicsRequests(u32 graphicsRequestsAddress);
extern u32 List_Remove(u32 listHeadAddress, u8 *node);
extern void Mem_Free(void *allocation);
extern u32 SpriteAnim_ArePaletteUpdatesEnabled(SpriteAnimation *animation);
extern void SpriteAnim_SetPaletteUpdatesEnabled(SpriteAnimation *animation, u32 enabled);

#pragma opt_strength_reduction off
void SpriteAnim_TransferRenderState(SpriteAnimManager *manager, SpriteAnimation *destinationAnimation, SpriteAnimation *sourceAnimation)
{
    SpriteAnimationLayer *destinationLayers;
    SpriteAnimationLayer *sourceLayers;
    s32 layerIndex;
    if (sourceAnimation->flags & SPRITE_ANIMATION_FLAG_SHARED) return;
    if (destinationAnimation->flags & SPRITE_ANIMATION_FLAG_SHARED) return;
    if (destinationAnimation == sourceAnimation) return;
    destinationAnimation->instances = sourceAnimation->instances;
    sourceAnimation->instances = 0;
    sourceLayers = sourceAnimation->layers;
    destinationLayers = destinationAnimation->layers;
    layerIndex = 0;
    goto cond;
body:
    {
        SpriteAnimationLayer *destinationLayer = &destinationLayers[layerIndex];
        SpriteAnimationLayer *sourceLayer = &sourceLayers[layerIndex];
        if (destinationLayer->textureSource != 0) {
            manager->freeTexture((void *)destinationLayer->textureAddress);
            destinationLayer->textureSource = 0;
        }
        if (destinationLayer->paletteSource != 0) {
            manager->freePalette((void *)destinationLayer->paletteAddress);
            destinationLayer->paletteSource = 0;
        }
        if (layerIndex < destinationAnimation->layerCount) {
            destinationLayer->textureRange = sourceLayer->textureRange;
            destinationLayer->paletteRange = sourceLayer->paletteRange;
            sourceLayer->textureSource = 0;
            sourceLayer->paletteSource = 0;
            destinationLayer->pieceTable = sourceLayer->pieceTable;
            destinationLayer->currentCommand = sourceLayer->currentCommand;
            destinationLayer->animationEntry = sourceLayer->animationEntry;
        } else {
            if (sourceLayer->textureSource != 0) {
                manager->freeTexture((void *)sourceLayer->textureAddress);
                sourceLayer->textureSource = 0;
            }
            if (sourceLayer->paletteSource != 0) {
                manager->freePalette((void *)sourceLayer->paletteAddress);
                sourceLayer->paletteSource = 0;
            }
            sourceLayer->pieceTable = 0;
            sourceLayer->currentCommand = 0;
        }
        sourceLayer->loadedGraphicsId = 0xffff;
        sourceLayer->loadedPaletteIndex = 0xff;
        destinationLayer->loadedGraphicsId = 0xffff;
        destinationLayer->loadedPaletteIndex = 0xff;
        destinationLayer->commandDuration = 0;
        destinationLayer->commandElapsed = 0;
        destinationLayer->nextCommandIndex = 0;
        if (sourceLayer->graphicsRequest != 0) {
            SpriteResource_FreeGraphicsRequests(*(u32 *)(sourceLayer->graphicsRequest + 0x18));
            manager->resourceCache->pendingLoads = (void *)List_Remove((u32)manager->resourceCache->pendingLoads, sourceLayer->graphicsRequest);
            Mem_Free(sourceLayer->graphicsRequest);
            sourceLayer->graphicsRequest = 0;
        }
        layerIndex++;
    }
cond:
    if (layerIndex < sourceAnimation->layerCount) goto body;
    destinationAnimation->paletteOverride = sourceAnimation->paletteOverride;
    SpriteAnim_SetPaletteUpdatesEnabled(destinationAnimation, SpriteAnim_ArePaletteUpdatesEnabled(sourceAnimation));
    sourceAnimation->flags = sourceAnimation->flags & ~SPRITE_ANIMATION_FLAG_ENABLED;
    destinationAnimation->flags = destinationAnimation->flags & ~0x1080;
}
