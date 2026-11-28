#include "types.h"

typedef struct SpriteCompactionPayloadNodePrefixView { struct SpriteCompactionPayloadNodePrefixView *next; u8 p0[0xc]; void *payloadData; void *f14; u8 p1[0x0c]; void *f24; } SpriteCompactionPayloadNodePrefixView;
typedef struct {
    u8 pad[0x3dc0]; SpriteCompactionPayloadNodePrefixView *l0, *l4, *l8, *lc; u8 p1[8]; void *(*allocPrimaryBuffer)(void *); void *(*allocFallbackBuffer)(void *);
} SpriteCompactionResourceCachePrefixView;
typedef struct SpriteCompactionResourceEntryPrefixView { u8 p0[0x10]; u8 *payloadData; u8 p1[4]; struct SpriteCompactionResourceEntryPrefixView *frameTableEntry; u16 resourceId; } SpriteCompactionResourceEntryPrefixView;
typedef struct { SpriteCompactionResourceEntryPrefixView *animationEntry; u8 *pieceTable; u8 *currentCommand; u8 p0[8]; void *textureSource; u8 p1[0x18]; s8 nextCommandIndex; s8 currentCommandIndex; s16 commandElapsed; s16 commandDuration; u8 p2[0x44 - 0x36]; } SpriteCompactionLayerView;
typedef struct SpriteCompactionInstancePrefixView { struct SpriteCompactionInstancePrefixView *next; u8 p0[0x2c]; SpriteCompactionLayerView layers[4]; u8 p1[0x140 - 0x30 - 4 * 0x44]; s16 layerCount; } SpriteCompactionInstancePrefixView;
typedef struct { u8 pad[0x5fa0]; SpriteCompactionResourceCachePrefixView *resourceCache; SpriteCompactionInstancePrefixView *animationInstances; } SpriteCompactionManagerPrefixView;

extern void MI_CpuCopy8(void *source, void *destination, void *byteCountCarrier);
extern void Mem_Free(void *allocation);
extern void Mem_AllocateAndFreeLargestHeap6Block(void);
extern void *List_FindByKey(void *listHead, u32 key);

#pragma opt_strength_reduction off
#define LOOPA(head, fld) \
    managerAlias = manager; \
    resourceEntry = managerAlias->resourceCache->head; \
    goto c##head##fld; \
b##head##fld: \
    byteCountCarrier = resourceEntry->fld; \
    if (resourceEntry->payloadData != 0) { \
        replacementBuffer = managerAlias->resourceCache->allocFallbackBuffer(byteCountCarrier); \
        MI_CpuCopy8(resourceEntry->payloadData, replacementBuffer, byteCountCarrier); \
        Mem_Free(resourceEntry->payloadData); \
        resourceEntry->payloadData = replacementBuffer; \
    } \
    resourceEntry = resourceEntry->next; \
c##head##fld: \
    if (resourceEntry != 0) goto b##head##fld;

#define LOOPB(head, fld) \
    managerAlias = manager; \
    resourceEntry = managerAlias->resourceCache->head; \
    goto d##head##fld; \
e##head##fld: \
    byteCountCarrier = resourceEntry->fld; \
    if (resourceEntry->payloadData != 0) { \
        replacementBuffer = managerAlias->resourceCache->allocPrimaryBuffer(byteCountCarrier); \
        if (replacementBuffer == 0) goto n##head##fld; \
        MI_CpuCopy8(resourceEntry->payloadData, replacementBuffer, byteCountCarrier); \
        Mem_Free(resourceEntry->payloadData); \
        resourceEntry->payloadData = replacementBuffer; \
    } \
n##head##fld: \
    resourceEntry = resourceEntry->next; \
d##head##fld: \
    if (resourceEntry != 0) goto e##head##fld;

void SpriteAnim_CompactResourceBuffers(SpriteCompactionManagerPrefixView *manager)
{
    SpriteCompactionPayloadNodePrefixView *resourceEntry;
    void *byteCountCarrier;
    SpriteCompactionManagerPrefixView *managerAlias;
    void *replacementBuffer;
    SpriteCompactionInstancePrefixView *animationInstance;
    s32 layerIndex;
    SpriteCompactionLayerView *layer;

    LOOPA(lc, f14)
    LOOPA(l8, f14)
    LOOPA(l0, f24)
    LOOPA(l4, f14)
    Mem_AllocateAndFreeLargestHeap6Block();
    LOOPB(l4, f14)
    LOOPB(l0, f24)
    LOOPB(lc, f14)
    LOOPB(l8, f14)
    animationInstance = manager->animationInstances;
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
            commandTable = layer->animationEntry->payloadData;
            commandCount = *(s16 *)commandTable;
            if ((s32)commandIndex >= commandCount) {
                commandIndex = (u16)(commandCount - 1);
            }
            layer->currentCommand = commandTable + 4 + commandIndex * 16;
            graphicsId = layer->currentCommand[7];
            layer->pieceTable = layer->animationEntry->frameTableEntry->payloadData + *(u16 *)(layer->animationEntry->frameTableEntry->payloadData + graphicsId * 8);
            if (layer->textureSource != 0) {
                u8 *graphicsEntryBytes = List_FindByKey(manager->resourceCache->l4, graphicsId | ((u32)layer->animationEntry->resourceId << 16));
                if (graphicsEntryBytes != 0 && *(void **)(graphicsEntryBytes + 0x10) != 0) {
                    layer->textureSource = *(void **)(graphicsEntryBytes + 0x10);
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
