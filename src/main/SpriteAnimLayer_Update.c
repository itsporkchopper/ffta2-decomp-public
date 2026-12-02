#include "sprite_resource.h"

extern u32 SpriteAnim_GetPaletteSize(u32 paletteSizeCode);
extern u8 *List_FindByKey(void *node, u32 key);
extern u8 *SpriteResource_RequestFrameGraphics(void *cache, u32 resourceId, u32 graphicsId, void *animationEntry);
extern s32 GraphicsTransferQueue_IsWithinByteBudget(u32 additionalByteCount);
extern s32 TransferQueue_PushPriority(u32 a, u32 b, u32 c, u32 d);
extern void SpriteAnim_FreeTextureRange(void *manager, u32 rangeStart);
extern u32 SpriteAnim_AllocTextureRange(void *manager, u32 size);
extern void SpriteAnim_FreePaletteRange(void *manager, u32 rangeStart);
extern u32 SpriteAnim_AllocPaletteRange(void *manager, u32 size);
extern void SpriteAnim_OnFrameGraphicsLoaded(u32 completedGraphicsRequest, SpriteAnimManager *manager);

typedef u32 (*SpriteRangeAllocCallback)(u32);
typedef void (*SpriteRangeFreeCallback)(u32);
typedef s32 (*Fn5)(u32, u32, u32, u32, u32);

typedef struct {
    u8 pad[0x10];
    s16 *f10;
} Tab;

static inline BOOL hibit(u32 k)
{
    return (k & 0x80000000) != 0;
}

typedef struct {
    u8 pad[0x10];
    u8 *frameTableData;
} SpriteFrameTableEntryView;

typedef struct {
    u8 pad[0x10];
    u8 *commandData;
    u8 pad2[4];
    SpriteFrameTableEntryView *frameTableEntry;
    u16 resourceId;
} SpriteAnimationEntryView;




typedef struct {
    u8 pad[8];
    s32 refCount;
    u8 pad2[4];
    u32 graphicsData;
    u8 pad3[0x64 - 0x14];
    void *completionCallback;
    void *callbackArgument;
} SpriteResourceEntryAccessView;


#pragma opt_propagation off

u32 SpriteAnimLayer_Update(SpriteAnimManager *manager, SpriteAnimationLayer *layer, u32 a2, u32 a3, u32 flags, u32 paletteOverride, u32 skipResourceUpdates)
{
    u32 shouldUploadPalette;
    u8 *command;
    SpriteResourceEntryAccessView *graphicsEntry;
    u32 updateResult = 0;
    u8 *r6;
    u32 paletteBytes;
    u32 textureAllocated;
    u32 paletteIndex;
    u32 graphicsKey;

    if ((flags & SPRITE_ANIMATION_FLAG_ENABLED) == 0) return 0;
    if (layer->commandElapsed < layer->commandDuration) {
        command = layer->currentCommand;
        if (command != 0 && layer->loadedGraphicsId != 0xffff) goto l56c;
        command = (u8 *)((SpriteAnimationEntryView *)layer->animationEntry)->commandData + 4 + layer->currentCommandIndex * 16;
        layer->currentCommand = command;
    } else {
        command = (u8 *)((SpriteAnimationEntryView *)layer->animationEntry)->commandData + 4 + layer->nextCommandIndex * 16;
        layer->currentCommand = command;
    }
l56c:
    if ((layer->layerFlags & SPRITE_ANIMATION_LAYER_FLAG_UPLOAD_PENDING) == 0) {
        layer->currentCommand = command;
        if ((flags & SPRITE_ANIMATION_FLAG_PAUSED) == 0 && (layer->layerFlags & SPRITE_ANIMATION_LAYER_FLAG_PAUSED) == 0) {
            layer->commandElapsed = layer->commandElapsed + 1;
            if (layer->commandElapsed >= layer->commandDuration) layer->commandElapsed = layer->commandDuration;
            if (layer->commandDuration != 0) {
                if (layer->commandDuration == 0) goto l664;
                if (layer->commandDuration > layer->commandElapsed) goto l664;
            }
            if ((flags & SPRITE_ANIMATION_FLAG_LOOPING) == 0) {
                if (*(s16 *)((SpriteAnimationEntryView *)layer->animationEntry)->commandData <= layer->currentCommandIndex + 1) updateResult |= 2;
            }
            layer->currentCommandIndex = layer->nextCommandIndex;
            command = (u8 *)((SpriteAnimationEntryView *)layer->animationEntry)->commandData + 4 + layer->nextCommandIndex * 16;
            layer->currentCommand = command;
            layer->commandElapsed = (updateResult & 2) ? *(u16 *)(command + 2) : 0;
            layer->commandDuration = *(u16 *)(command + 2);
            layer->nextCommandIndex = layer->nextCommandIndex + 1;
            if (*(s16 *)((SpriteAnimationEntryView *)layer->animationEntry)->commandData > layer->nextCommandIndex) goto l664;
            if ((flags & SPRITE_ANIMATION_FLAG_LOOPING) != 0) {
                layer->nextCommandIndex = 0;
                updateResult |= 4;
                goto l664;
            }
            layer->nextCommandIndex = *(s16 *)((SpriteAnimationEntryView *)layer->animationEntry)->commandData - 1;
        }
    }
l664:
    if (skipResourceUpdates != 0 || (layer->layerFlags & SPRITE_ANIMATION_LAYER_FLAG_NO_RESOURCE_UPDATES)) goto l1b1c;
    paletteBytes = SpriteAnim_GetPaletteSize(((SpriteAnimationEntryView *)layer->animationEntry)->commandData[3]);
    if (command[0] == 1) {
        if (layer->loadedGraphicsId == command[7] && (flags & SPRITE_ANIMATION_FLAG_FRAME_LOADED)) goto l918;
        textureAllocated = 0;
        if (layer->graphicsRequest != 0) return updateResult;
        graphicsKey = command[7] | (((SpriteAnimationEntryView *)layer->animationEntry)->resourceId << 16);
        graphicsEntry = (SpriteResourceEntryAccessView *)List_FindByKey(manager->resourceCache->graphicsEntries, graphicsKey);
        if (graphicsEntry == 0) {
            graphicsKey = ((((SpriteAnimationEntryView *)layer->animationEntry)->resourceId << 16) | command[7]) | 0x80000000;
            graphicsEntry = (SpriteResourceEntryAccessView *)List_FindByKey(manager->resourceCache->graphicsEntries, graphicsKey);
            if (graphicsEntry == 0) {
                layer->graphicsRequest = SpriteResource_RequestFrameGraphics(manager->resourceCache, ((SpriteAnimationEntryView *)layer->animationEntry)->resourceId, command[7], ((SpriteAnimationEntryView *)layer->animationEntry));
                if (((SpriteResourceEntryAccessView *)layer->graphicsRequest)->completionCallback == 0) {
                    ((SpriteResourceEntryAccessView *)layer->graphicsRequest)->completionCallback = (void *)SpriteAnim_OnFrameGraphicsLoaded;
                    ((SpriteResourceEntryAccessView *)layer->graphicsRequest)->callbackArgument = manager;
                }
                return updateResult;
            }
        }
        r6 = ((SpriteAnimationEntryView *)layer->animationEntry)->frameTableEntry->frameTableData + command[7] * 8;
        if (layer->loadedPaletteIndex == command[1] + layer->paletteIndexOffset) paletteBytes = 0;
        if (GraphicsTransferQueue_IsWithinByteBudget(*(u16 *)(r6 + 2) + paletteBytes) == 0) {
            layer->layerFlags |= SPRITE_ANIMATION_LAYER_FLAG_UPLOAD_PENDING;
            return updateResult;
        }
        layer->layerFlags &= ~SPRITE_ANIMATION_LAYER_FLAG_UPLOAD_PENDING;
        if (*(u16 *)(r6 + 2) != layer->textureByteCount) {
            if (layer->textureSource != 0) {
                if (flags & SPRITE_ANIMATION_FLAG_SHARED) {
                    SpriteAnim_FreeTextureRange(manager, layer->textureAddress);
                } else {
                    manager->freeTexture((void *)layer->textureAddress);
                }
            }
            if (flags & SPRITE_ANIMATION_FLAG_SHARED) {
                layer->textureAddress = SpriteAnim_AllocTextureRange(manager, *(u16 *)(r6 + 2));
                textureAllocated = 1;
            } else {
                layer->textureAddress = manager->allocTexture(*(u16 *)(r6 + 2));
                textureAllocated = 1;
            }
        }
        layer->textureByteCount = *(u16 *)(r6 + 2);
        layer->textureSource = graphicsEntry->graphicsData;
        if (textureAllocated != 0 || (flags & SPRITE_ANIMATION_FLAG_NO_REUSE_TEXTURE_UPLOAD) == 0) {
            if (TransferQueue_PushPriority(0, layer->textureAddress, layer->textureSource, layer->textureByteCount) == 0) {
                layer->layerFlags |= SPRITE_ANIMATION_LAYER_FLAG_UPLOAD_PENDING;
                return updateResult;
            }
        }
        layer->layerFlags &= ~SPRITE_ANIMATION_LAYER_FLAG_UPLOAD_PENDING;
        if (hibit(graphicsKey)) {
            graphicsEntry->refCount = graphicsEntry->refCount - 1;
        }
        layer->pieceTable = ((SpriteAnimationEntryView *)layer->animationEntry)->frameTableEntry->frameTableData + *(u16 *)r6;
        updateResult |= 1;
        layer->loadedGraphicsId = command[7];
    }
l918:
    if (command[0] == 1 || command[0] == 5) {
        layer->paletteIndex = command[1];
    }
    paletteIndex = layer->paletteIndex & 0xff;
    if ((flags & SPRITE_ANIMATION_FLAG_LAYER_PALETTES) || (layer->layerFlags & SPRITE_ANIMATION_LAYER_FLAG_OWN_PALETTE)) {
        shouldUploadPalette = 1;
    } else {
        shouldUploadPalette = 0;
    }
    if (layer->layerFlags & SPRITE_ANIMATION_LAYER_FLAG_NO_PALETTE_UPLOADS) shouldUploadPalette = 0;
    if (layer->loadedPaletteIndex != paletteIndex + layer->paletteIndexOffset && shouldUploadPalette != 0 && paletteBytes != 0) {
        if (GraphicsTransferQueue_IsWithinByteBudget(paletteBytes) == 0) {
            layer->layerFlags |= SPRITE_ANIMATION_LAYER_FLAG_UPLOAD_PENDING;
            return updateResult;
        }
        layer->layerFlags &= ~SPRITE_ANIMATION_LAYER_FLAG_UPLOAD_PENDING;
        if (paletteBytes != layer->paletteByteCount) {
            if (layer->paletteSource != 0) {
                if (flags & SPRITE_ANIMATION_FLAG_SHARED) {
                    SpriteAnim_FreePaletteRange(manager, layer->paletteAddress);
                } else {
                    manager->freePalette((void *)layer->paletteAddress);
                }
            }
            if (flags & SPRITE_ANIMATION_FLAG_SHARED) {
                layer->paletteAddress = SpriteAnim_AllocPaletteRange(manager, paletteBytes);
            } else {
                layer->paletteAddress = manager->allocPalette(paletteBytes);
            }
        }
        layer->paletteByteCount = paletteBytes;
        r6 = List_FindByKey(manager->resourceCache->paletteEntries, ((SpriteAnimationEntryView *)layer->animationEntry)->resourceId);
        if (paletteOverride != 0 && (layer->layerFlags & SPRITE_ANIMATION_LAYER_FLAG_OWN_PALETTE) == 0) {
            layer->paletteSource = paletteOverride;
        } else {
            layer->paletteSource = (u32)(*(u8 **)(r6 + 0x10) + paletteIndex * 16 + layer->paletteByteCount * layer->paletteIndexOffset);
        }
        if ((flags & SPRITE_ANIMATION_FLAG_NO_PALETTE_UPDATES) == 0) {
            if (layer->paletteUploadCallback != 0) {
                if (layer->paletteUploadCallback(1, layer->paletteAddress, layer->paletteSource, layer->paletteByteCount, layer->paletteUploadArgument) == 0) {
                    layer->layerFlags |= SPRITE_ANIMATION_LAYER_FLAG_UPLOAD_PENDING;
                    return updateResult;
                }
            } else {
                if (TransferQueue_PushPriority(1, layer->paletteAddress, layer->paletteSource, layer->paletteByteCount) == 0) {
                    layer->layerFlags |= SPRITE_ANIMATION_LAYER_FLAG_UPLOAD_PENDING;
                    return updateResult;
                }
            }
            layer->layerFlags &= ~SPRITE_ANIMATION_LAYER_FLAG_UPLOAD_PENDING;
            layer->loadedPaletteIndex = paletteIndex + layer->paletteIndexOffset;
        } else {
            layer->loadedPaletteIndex = paletteIndex + layer->paletteIndexOffset;
        }
    }
l1b1c:
    if (layer->commandDuration == 0 && (flags & SPRITE_ANIMATION_FLAG_PAUSED) == 0 && ((flags & SPRITE_ANIMATION_FLAG_LOOPING) || (updateResult & 2) == 0)) {
        updateResult |= SpriteAnimLayer_Update(manager, layer, a2, a3, flags, paletteOverride, skipResourceUpdates);
    }
    return updateResult;
}
