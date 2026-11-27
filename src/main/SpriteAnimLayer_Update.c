#include "types.h"

extern u32 SpriteAnim_GetPaletteSize(u32 a);
extern u8 *List_FindByKey(void *l, u32 k);
extern u8 *SpriteResource_RequestFrameGraphics(void *c, u32 a, u32 b, void *d);
extern s32 GraphicsTransferQueue_IsWithinByteBudget(u32 a);
extern s32 TransferQueue_PushPriority(u32 a, u32 b, u32 c, u32 d);
extern void SpriteAnim_FreeTextureRange(void *g, u32 v);
extern u32 SpriteAnim_AllocTextureRange(void *g, u32 v);
extern void SpriteAnim_FreePaletteRange(void *g, u32 v);
extern u32 SpriteAnim_AllocPaletteRange(void *g, u32 v);
extern void SpriteAnim_OnFrameGraphicsLoaded(void);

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
    SpriteAnimationEntryView *animationEntry;
    u8 *pieceTable;
    u8 *currentCommand;
    u8 *graphicsRequest;
    u32 textureAddress;
    u32 textureSource;
    u32 textureByteCount;
    u32 paletteAddress;
    u32 paletteSource;
    u32 paletteByteCount;
    u16 loadedGraphicsId;
    u8 loadedPaletteIndex;
    u8 paletteIndexOffset;
    u8 pad2c[4];
    s8 nextCommandIndex;
    s8 currentCommandIndex;
    s16 commandElapsed;
    s16 commandDuration;
    u16 layerFlags;
    u16 paletteIndex;
    u8 pad3a[2];
    s32 (*paletteUploadCallback)(u32, u32, u32, u32, u32);
    u32 paletteUploadArgument;
} SpriteAnimLayerStateView;

typedef struct {
    u8 pad[0x3dc4];
    void *graphicsEntries;
    u8 pad2[0x3dcc - 0x3dc8];
    void *paletteEntries;
} SpriteResourceCacheView;

typedef struct {
    u8 pad[0x5fa0];
    SpriteResourceCacheView *resourceCache;
} SpriteAnimManagerView;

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

u32 SpriteAnimLayer_Update(SpriteAnimManagerView *manager, SpriteAnimLayerStateView *layer, u32 a2, u32 a3, u32 flags, u32 paletteOverride, u32 skipResourceUpdates)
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

    if ((flags & 1) == 0) return 0;
    if (layer->commandElapsed < layer->commandDuration) {
        command = layer->currentCommand;
        if (command != 0 && layer->loadedGraphicsId != 0xffff) goto l56c;
        command = (u8 *)layer->animationEntry->commandData + 4 + layer->currentCommandIndex * 16;
        layer->currentCommand = command;
    } else {
        command = (u8 *)layer->animationEntry->commandData + 4 + layer->nextCommandIndex * 16;
        layer->currentCommand = command;
    }
l56c:
    if ((layer->layerFlags & 0x10) == 0) {
        layer->currentCommand = command;
        if ((flags & 0x200) == 0 && (layer->layerFlags & 1) == 0) {
            layer->commandElapsed = layer->commandElapsed + 1;
            if (layer->commandElapsed >= layer->commandDuration) layer->commandElapsed = layer->commandDuration;
            if (layer->commandDuration != 0) {
                if (layer->commandDuration == 0) goto l664;
                if (layer->commandDuration > layer->commandElapsed) goto l664;
            }
            if ((flags & 0x400) == 0) {
                if (*(s16 *)layer->animationEntry->commandData <= layer->currentCommandIndex + 1) updateResult |= 2;
            }
            layer->currentCommandIndex = layer->nextCommandIndex;
            command = (u8 *)layer->animationEntry->commandData + 4 + layer->nextCommandIndex * 16;
            layer->currentCommand = command;
            layer->commandElapsed = (updateResult & 2) ? *(u16 *)(command + 2) : 0;
            layer->commandDuration = *(u16 *)(command + 2);
            layer->nextCommandIndex = layer->nextCommandIndex + 1;
            if (*(s16 *)layer->animationEntry->commandData > layer->nextCommandIndex) goto l664;
            if ((flags & 0x400) != 0) {
                layer->nextCommandIndex = 0;
                updateResult |= 4;
                goto l664;
            }
            layer->nextCommandIndex = *(s16 *)layer->animationEntry->commandData - 1;
        }
    }
l664:
    if (skipResourceUpdates != 0 || (layer->layerFlags & 8)) goto l1b1c;
    paletteBytes = SpriteAnim_GetPaletteSize(layer->animationEntry->commandData[3]);
    if (command[0] == 1) {
        if (layer->loadedGraphicsId == command[7] && (flags & 0x100)) goto l918;
        textureAllocated = 0;
        if (layer->graphicsRequest != 0) return updateResult;
        graphicsKey = command[7] | (layer->animationEntry->resourceId << 16);
        graphicsEntry = (SpriteResourceEntryAccessView *)List_FindByKey(manager->resourceCache->graphicsEntries, graphicsKey);
        if (graphicsEntry == 0) {
            graphicsKey = ((layer->animationEntry->resourceId << 16) | command[7]) | 0x80000000;
            graphicsEntry = (SpriteResourceEntryAccessView *)List_FindByKey(manager->resourceCache->graphicsEntries, graphicsKey);
            if (graphicsEntry == 0) {
                layer->graphicsRequest = SpriteResource_RequestFrameGraphics(manager->resourceCache, layer->animationEntry->resourceId, command[7], layer->animationEntry);
                if (((SpriteResourceEntryAccessView *)layer->graphicsRequest)->completionCallback == 0) {
                    ((SpriteResourceEntryAccessView *)layer->graphicsRequest)->completionCallback = (void *)SpriteAnim_OnFrameGraphicsLoaded;
                    ((SpriteResourceEntryAccessView *)layer->graphicsRequest)->callbackArgument = manager;
                }
                return updateResult;
            }
        }
        r6 = layer->animationEntry->frameTableEntry->frameTableData + command[7] * 8;
        if (layer->loadedPaletteIndex == command[1] + layer->paletteIndexOffset) paletteBytes = 0;
        if (GraphicsTransferQueue_IsWithinByteBudget(*(u16 *)(r6 + 2) + paletteBytes) == 0) {
            layer->layerFlags |= 0x10;
            return updateResult;
        }
        layer->layerFlags &= ~0x10;
        if (*(u16 *)(r6 + 2) != layer->textureByteCount) {
            if (layer->textureSource != 0) {
                if (flags & 0x100000) {
                    SpriteAnim_FreeTextureRange(manager, layer->textureAddress);
                } else {
                    (*(SpriteRangeFreeCallback *)((u8 *)manager + 0x5fc0))(layer->textureAddress);
                }
            }
            if (flags & 0x100000) {
                layer->textureAddress = SpriteAnim_AllocTextureRange(manager, *(u16 *)(r6 + 2));
                textureAllocated = 1;
            } else {
                layer->textureAddress = (*(SpriteRangeAllocCallback *)((u8 *)manager + 0x5fb8))(*(u16 *)(r6 + 2));
                textureAllocated = 1;
            }
        }
        layer->textureByteCount = *(u16 *)(r6 + 2);
        layer->textureSource = graphicsEntry->graphicsData;
        if (textureAllocated != 0 || (flags & 0x40000000) == 0) {
            if (TransferQueue_PushPriority(0, layer->textureAddress, layer->textureSource, layer->textureByteCount) == 0) {
                layer->layerFlags |= 0x10;
                return updateResult;
            }
        }
        layer->layerFlags &= ~0x10;
        if (hibit(graphicsKey)) {
            graphicsEntry->refCount = graphicsEntry->refCount - 1;
        }
        layer->pieceTable = layer->animationEntry->frameTableEntry->frameTableData + *(u16 *)r6;
        updateResult |= 1;
        layer->loadedGraphicsId = command[7];
    }
l918:
    if (command[0] == 1 || command[0] == 5) {
        layer->paletteIndex = command[1];
    }
    paletteIndex = layer->paletteIndex & 0xff;
    if ((flags & 0x10000) || (layer->layerFlags & 2)) {
        shouldUploadPalette = 1;
    } else {
        shouldUploadPalette = 0;
    }
    if (layer->layerFlags & 0x20) shouldUploadPalette = 0;
    if (layer->loadedPaletteIndex != paletteIndex + layer->paletteIndexOffset && shouldUploadPalette != 0 && paletteBytes != 0) {
        if (GraphicsTransferQueue_IsWithinByteBudget(paletteBytes) == 0) {
            layer->layerFlags |= 0x10;
            return updateResult;
        }
        layer->layerFlags &= ~0x10;
        if (paletteBytes != layer->paletteByteCount) {
            if (layer->paletteSource != 0) {
                if (flags & 0x100000) {
                    SpriteAnim_FreePaletteRange(manager, layer->paletteAddress);
                } else {
                    (*(SpriteRangeFreeCallback *)((u8 *)manager + 0x5fc4))(layer->paletteAddress);
                }
            }
            if (flags & 0x100000) {
                layer->paletteAddress = SpriteAnim_AllocPaletteRange(manager, paletteBytes);
            } else {
                layer->paletteAddress = (*(SpriteRangeAllocCallback *)((u8 *)manager + 0x5fbc))(paletteBytes);
            }
        }
        layer->paletteByteCount = paletteBytes;
        r6 = List_FindByKey(manager->resourceCache->paletteEntries, layer->animationEntry->resourceId);
        if (paletteOverride != 0 && (layer->layerFlags & 2) == 0) {
            layer->paletteSource = paletteOverride;
        } else {
            layer->paletteSource = (u32)(*(u8 **)(r6 + 0x10) + paletteIndex * 16 + layer->paletteByteCount * layer->paletteIndexOffset);
        }
        if ((flags & 0x20000) == 0) {
            if (layer->paletteUploadCallback != 0) {
                if (layer->paletteUploadCallback(1, layer->paletteAddress, layer->paletteSource, layer->paletteByteCount, layer->paletteUploadArgument) == 0) {
                    layer->layerFlags |= 0x10;
                    return updateResult;
                }
            } else {
                if (TransferQueue_PushPriority(1, layer->paletteAddress, layer->paletteSource, layer->paletteByteCount) == 0) {
                    layer->layerFlags |= 0x10;
                    return updateResult;
                }
            }
            layer->layerFlags &= ~0x10;
            layer->loadedPaletteIndex = paletteIndex + layer->paletteIndexOffset;
        } else {
            layer->loadedPaletteIndex = paletteIndex + layer->paletteIndexOffset;
        }
    }
l1b1c:
    if (layer->commandDuration == 0 && (flags & 0x200) == 0 && ((flags & 0x400) || (updateResult & 2) == 0)) {
        updateResult |= SpriteAnimLayer_Update(manager, layer, a2, a3, flags, paletteOverride, skipResourceUpdates);
    }
    return updateResult;
}
