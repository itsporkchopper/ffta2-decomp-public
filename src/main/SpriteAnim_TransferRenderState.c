#include "types.h"

typedef struct { u32 address, sourceAddress, byteCount; } SpriteAnimTransferRangeState;
typedef struct {
    u32 animationEntryAddress, pieceTableAddress, currentCommandAddress; u8 *graphicsRequest; SpriteAnimTransferRangeState textureRange; SpriteAnimTransferRangeState paletteRange; u16 loadedGraphicsId; u8 loadedPaletteIndex; u8 p0[5]; u8 nextCommandIndex; u8 p1; u16 commandElapsed, commandDuration; u8 p2[0x44 - 0x36];
} SpriteAnimTransferLayerView;
typedef struct {
    u8 p0[0x30]; SpriteAnimTransferLayerView layerStates[4]; u8 p1[0x140 - 0x30 - 4 * 0x44]; s16 layerCount; u8 p2[0x144 - 0x142]; u32 animationFlags; u8 p3[4]; u32 paletteOverrideAddress; u32 instancesAddress;
} SpriteAnimationRenderTransferView;
typedef struct {
    u8 p0[0x5fa0]; u8 *resourceCache; u8 p1[0x5fc0 - 0x5fa4]; void (*freeTextureRangeCallback)(u32); void (*freePaletteRangeCallback)(u32);
} SpriteAnimTransferManagerPrefixView;

extern void SpriteResource_FreeGraphicsRequests(u32 graphicsRequestsAddress);
extern u32 List_Remove(u32 listHeadAddress, u8 *node);
extern void Mem_Free(void *allocation);
extern u32 SpriteAnim_ArePaletteUpdatesEnabled(SpriteAnimationRenderTransferView *animation);
extern void SpriteAnim_SetPaletteUpdatesEnabled(SpriteAnimationRenderTransferView *animation, u32 enabled);

#pragma opt_strength_reduction off
void SpriteAnim_TransferRenderState(SpriteAnimTransferManagerPrefixView *manager, SpriteAnimationRenderTransferView *destinationAnimation, SpriteAnimationRenderTransferView *sourceAnimation)
{
    SpriteAnimTransferLayerView *destinationLayers;
    SpriteAnimTransferLayerView *sourceLayers;
    s32 layerIndex;
    if (sourceAnimation->animationFlags & 0x100000) return;
    if (destinationAnimation->animationFlags & 0x100000) return;
    if (destinationAnimation == sourceAnimation) return;
    destinationAnimation->instancesAddress = sourceAnimation->instancesAddress;
    sourceAnimation->instancesAddress = 0;
    sourceLayers = sourceAnimation->layerStates;
    destinationLayers = destinationAnimation->layerStates;
    layerIndex = 0;
    goto cond;
body:
    {
        SpriteAnimTransferLayerView *destinationLayer = &destinationLayers[layerIndex];
        SpriteAnimTransferLayerView *sourceLayer = &sourceLayers[layerIndex];
        if (destinationLayer->textureRange.sourceAddress != 0) {
            manager->freeTextureRangeCallback(destinationLayer->textureRange.address);
            destinationLayer->textureRange.sourceAddress = 0;
        }
        if (destinationLayer->paletteRange.sourceAddress != 0) {
            manager->freePaletteRangeCallback(destinationLayer->paletteRange.address);
            destinationLayer->paletteRange.sourceAddress = 0;
        }
        if (layerIndex < destinationAnimation->layerCount) {
            destinationLayer->textureRange = sourceLayer->textureRange;
            destinationLayer->paletteRange = sourceLayer->paletteRange;
            sourceLayer->textureRange.sourceAddress = 0;
            sourceLayer->paletteRange.sourceAddress = 0;
            destinationLayer->pieceTableAddress = sourceLayer->pieceTableAddress;
            destinationLayer->currentCommandAddress = sourceLayer->currentCommandAddress;
            destinationLayer->animationEntryAddress = sourceLayer->animationEntryAddress;
        } else {
            if (sourceLayer->textureRange.sourceAddress != 0) {
                manager->freeTextureRangeCallback(sourceLayer->textureRange.address);
                sourceLayer->textureRange.sourceAddress = 0;
            }
            if (sourceLayer->paletteRange.sourceAddress != 0) {
                manager->freePaletteRangeCallback(sourceLayer->paletteRange.address);
                sourceLayer->paletteRange.sourceAddress = 0;
            }
            sourceLayer->pieceTableAddress = 0;
            sourceLayer->currentCommandAddress = 0;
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
            *(u32 *)(manager->resourceCache + 0x3dd0) = List_Remove(*(u32 *)(manager->resourceCache + 0x3dd0), sourceLayer->graphicsRequest);
            Mem_Free(sourceLayer->graphicsRequest);
            sourceLayer->graphicsRequest = 0;
        }
        layerIndex++;
    }
cond:
    if (layerIndex < sourceAnimation->layerCount) goto body;
    destinationAnimation->paletteOverrideAddress = sourceAnimation->paletteOverrideAddress;
    SpriteAnim_SetPaletteUpdatesEnabled(destinationAnimation, SpriteAnim_ArePaletteUpdatesEnabled(sourceAnimation));
    sourceAnimation->animationFlags = sourceAnimation->animationFlags & ~1;
    destinationAnimation->animationFlags = destinationAnimation->animationFlags & ~0x1080;
}
