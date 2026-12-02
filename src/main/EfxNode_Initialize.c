#include "types.h"

#include "efx_element.h"
#include "efx_node.h"
#include "efx_sequence_state.h"

extern void *gEfxCurrentInstance;

extern void EfxNode_ResetState(EfxNode *, u32);
extern void *Mem_AllocTailByCategory(u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 EfxNode_Update(EfxNode *, s32);

/* Allocate o->f14 list nodes of SZ bytes, zero them and link them into a
 * doubly linked list (prev at +0x14, next at +0x18), tagging each with K. */
#define POOL(SZ, K) { \
    u8 *elementPoolBase; \
    elementPoolBase = Mem_AllocTailByCategory(node->elementCapacity * (SZ), 0); \
    if (elementPoolBase == 0) goto fail; \
    MI_CpuFill8(elementPoolBase, 0, node->elementCapacity * (SZ)); \
    node->freeHead = (EfxElement *)elementPoolBase; \
    node->activeHead = 0; \
    node->activeTail = 0; \
    node->elementPool = node->freeHead; \
    elementIndex = 0; \
    goto c##K; \
b##K: { \
    s32 elementByteOffset; \
    if (elementIndex == 0) { \
        elementByteOffset = elementIndex * (SZ); \
        ((EfxElement *)(elementPoolBase + elementByteOffset))->prev = 0; \
    } else { \
        elementByteOffset = elementIndex * (SZ); \
        ((EfxElement *)(elementPoolBase + elementByteOffset))->prev = (EfxElement *)(elementPoolBase + (elementIndex - 1) * (SZ)); \
    } \
    if (elementIndex == node->elementCapacity - 1) { \
        ((EfxElement *)(elementPoolBase + elementByteOffset))->next = 0; \
    } else { \
        ((EfxElement *)(elementPoolBase + elementByteOffset))->next = (EfxElement *)(elementPoolBase + (elementIndex + 1) * (SZ)); \
    } \
    ((EfxElement *)(elementPoolBase + elementByteOffset))->kind = (K); \
    } \
    elementIndex++; \
c##K: \
    if (elementIndex < node->elementCapacity) goto b##K; \
    } \
    break

/* Same, with the node offset written inline (case 0xd6). */
#define POOLP(SZ, K) { \
    u8 *elementPoolBase; \
    elementPoolBase = Mem_AllocTailByCategory(node->elementCapacity * (SZ), 0); \
    if (elementPoolBase == 0) goto fail; \
    MI_CpuFill8(elementPoolBase, 0, node->elementCapacity * (SZ)); \
    node->freeHead = (EfxElement *)elementPoolBase; \
    node->activeHead = 0; \
    node->activeTail = 0; \
    node->elementPool = node->freeHead; \
    elementIndex = 0; \
    goto c##K; \
b##K: \
    if (elementIndex == 0) { \
        ((EfxElement *)(elementPoolBase + elementIndex * (SZ)))->prev = 0; \
    } else { \
        ((EfxElement *)(elementPoolBase + elementIndex * (SZ)))->prev = (EfxElement *)(elementPoolBase + (elementIndex - 1) * (SZ)); \
    } \
    if (elementIndex == node->elementCapacity - 1) { \
        ((EfxElement *)(elementPoolBase + elementIndex * (SZ)))->next = 0; \
    } else { \
        ((EfxElement *)(elementPoolBase + elementIndex * (SZ)))->next = (EfxElement *)(elementPoolBase + (elementIndex + 1) * (SZ)); \
    } \
    ((EfxElement *)(elementPoolBase + elementIndex * (SZ)))->kind = (K); \
    elementIndex++; \
c##K: \
    if (elementIndex < node->elementCapacity) goto b##K; \
    } \
    break

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_lifetimes off
u32 EfxNode_Initialize(EfxNode *node, EfxNodeResource *nodeResource, EfxElementResource *elementResource, u32 emissionLifetimeTicks, u32 initialAccumulator, u32 compoundKey, u32 commandEntryId, EfxElement *sourceElement)
{
    s32 elementIndex;

    gEfxCurrentNode = node;
    EfxNode_ResetState(node, node->unk_0d);
    node->owningInstance = gEfxCurrentInstance;
    node->compoundKey = compoundKey;
    node->commandEntryId = commandEntryId;
    node->elementCapacity = nodeResource->elementCapacity;
    node->resourceId = nodeResource->id;
    node->nodeResource = nodeResource;
    node->sourceElement = sourceElement;
    node->initialized = 1;
    node->wholeEmissionAccumulator = 0;
    node->emissionAccumulatorFx12 = initialAccumulator;
    node->emissionLifetimeTicks = emissionLifetimeTicks;
    node->elementResource = elementResource;
    if (sourceElement != 0) {
        node->attachmentIndex = node->sourceElement->node->attachmentIndex;
    } else {
        node->attachmentIndex = gEfxCurrentCommandContext->attachmentContextIndex;
        node->sequenceAttachmentPlaybackEnabled = gEfxCurrentSequenceContext->attachmentPlaybackEnabled;
    }
    switch (elementResource->kind) {
    case 0: POOL(0x1f8, 0);
    case 2: POOL(0x260, 2);
    case 5: POOL(0x274, 5);
    case 0xa2: POOL(0x270, 0xa2);
    case 13: POOL(0x218, 13);
    case 14: POOL(0x214, 14);
    case 0xd2: POOL(0x204, 0xd2);
    case 0xd4: POOL(0x384, 0xd4);
    case 0xd5: POOL(0x228, 0xd5);
    case 0xd6: POOLP(0x200, 0xd6);
    case 15: POOL(0x4a8, 15);
    case 16: POOL(0x214, 16);
    case 1:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    default:
        break;
    }
    EfxNode_Update(node, 0);
    return 1;
fail:
    return 0;
}
