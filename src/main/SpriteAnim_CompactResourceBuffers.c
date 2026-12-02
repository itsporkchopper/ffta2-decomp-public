#include "sprite_resource.h"

typedef struct SpriteCompactionPayloadNodePrefixView { struct SpriteCompactionPayloadNodePrefixView *next; u8 p0[0xc]; void *payloadData; void *f14; u8 p1[0x0c]; void *f24; } SpriteCompactionPayloadNodePrefixView;
typedef struct SpriteCompactionResourceEntryPrefixView { u8 p0[0x10]; u8 *payloadData; u8 p1[4]; struct SpriteCompactionResourceEntryPrefixView *frameTableEntry; u16 resourceId; } SpriteCompactionResourceEntryPrefixView;

extern void MI_CpuCopy8(void *source, void *destination, void *byteCountCarrier);
extern void Mem_Free(void *allocation);
extern void Mem_AllocateAndFreeLargestHeap6Block(void);
extern void *List_FindByKey(void *listHead, u32 key);

#pragma opt_strength_reduction off
#define LOOPA(head, fld) \
    managerAlias = manager; \
    resourceEntry = (SpriteCompactionPayloadNodePrefixView *)managerAlias->resourceCache->head; \
    goto c##head##fld; \
b##head##fld: \
    byteCountCarrier = resourceEntry->fld; \
    if (resourceEntry->payloadData != 0) { \
        replacementBuffer = (void *)managerAlias->resourceCache->allocFallbackBuffer((s32)byteCountCarrier); \
        MI_CpuCopy8(resourceEntry->payloadData, replacementBuffer, byteCountCarrier); \
        Mem_Free(resourceEntry->payloadData); \
        resourceEntry->payloadData = replacementBuffer; \
    } \
    resourceEntry = resourceEntry->next; \
c##head##fld: \
    if (resourceEntry != 0) goto b##head##fld;

#define LOOPB(head, fld) \
    managerAlias = manager; \
    resourceEntry = (SpriteCompactionPayloadNodePrefixView *)managerAlias->resourceCache->head; \
    goto d##head##fld; \
e##head##fld: \
    byteCountCarrier = resourceEntry->fld; \
    if (resourceEntry->payloadData != 0) { \
        replacementBuffer = (void *)managerAlias->resourceCache->allocPrimaryBuffer((u32)byteCountCarrier); \
        if (replacementBuffer == 0) goto n##head##fld; \
        MI_CpuCopy8(resourceEntry->payloadData, replacementBuffer, byteCountCarrier); \
        Mem_Free(resourceEntry->payloadData); \
        resourceEntry->payloadData = replacementBuffer; \
    } \
n##head##fld: \
    resourceEntry = resourceEntry->next; \
d##head##fld: \
    if (resourceEntry != 0) goto e##head##fld;

void SpriteAnim_CompactResourceBuffers(SpriteAnimManager *manager)
{
    SpriteCompactionPayloadNodePrefixView *resourceEntry;
    void *byteCountCarrier;
    SpriteAnimManager *managerAlias;
    void *replacementBuffer;
    SpriteAnimation *animationInstance;
    s32 layerIndex;
    SpriteAnimationLayer *layer;

    LOOPA(paletteEntries, f14)
    LOOPA(frameTableEntries, f14)
    LOOPA(animationEntries, f24)
    LOOPA(graphicsEntries, f14)
    Mem_AllocateAndFreeLargestHeap6Block();
    LOOPB(graphicsEntries, f14)
    LOOPB(animationEntries, f24)
    LOOPB(paletteEntries, f14)
    LOOPB(frameTableEntries, f14)
    animationInstance = manager->activeAnimations;
    goto oc;
ob:
    layerIndex = 0;
    goto ic;
ib:
    {
            u32 graphicsId;
            u8 *commandTable;
            s32 commandCount;
            u32 commandIndex;
            layer = &animationInstance->layers[layerIndex];
            commandIndex = (layer->commandElapsed < layer->commandDuration) ? layer->currentCommandIndex : layer->nextCommandIndex;
            commandTable = ((SpriteCompactionResourceEntryPrefixView *)layer->animationEntry)->payloadData;
            commandCount = *(s16 *)commandTable;
            if ((s32)commandIndex >= commandCount) {
                commandIndex = (u16)(commandCount - 1);
            }
            layer->currentCommand = commandTable + 4 + commandIndex * 16;
            graphicsId = layer->currentCommand[7];
            layer->pieceTable = ((SpriteCompactionResourceEntryPrefixView *)layer->animationEntry)->frameTableEntry->payloadData + *(u16 *)(((SpriteCompactionResourceEntryPrefixView *)layer->animationEntry)->frameTableEntry->payloadData + graphicsId * 8);
            if (layer->textureSource != 0) {
                u8 *graphicsEntryBytes = List_FindByKey(manager->resourceCache->graphicsEntries, graphicsId | ((u32)((SpriteCompactionResourceEntryPrefixView *)layer->animationEntry)->resourceId << 16));
                if (graphicsEntryBytes != 0 && *(void **)(graphicsEntryBytes + 0x10) != 0) {
                    layer->textureSource = *(u32 *)(graphicsEntryBytes + 0x10);
                }
            }
        }
    layerIndex++;
ic:
    if (layerIndex < animationInstance->layerCount) goto ib;
    animationInstance = animationInstance->next;
oc:
    if (animationInstance != 0) goto ob;
}
