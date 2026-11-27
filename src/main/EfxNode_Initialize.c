#include "types.h"

typedef struct EfxElementPoolLinkPrefix {
    u8 kind;
    u8 pad1[0x13];
    struct EfxElementPoolLinkPrefix *prev;
    struct EfxElementPoolLinkPrefix *next;
} EfxElementPoolLinkPrefix;

typedef struct { u8 pad[0x44]; u8 elementKind; } EfxElementKindResourcePrefix;
typedef struct { u8 pad[0x6c]; s8 attachmentPlaybackEnabled : 1; } EfxSequenceAttachmentPlaybackView;

typedef struct EfxNodeInitializationStateView {
    u8 pad0[0x8];
    u32 owningInstanceAddress;
    u8 f0c;
    u8 f0d;
    u8 commandEntryId;
    u8 resourceId;
    u32 compoundKey;
    u16 elementCapacity;
    u16 sequentialEmissionIndex;
    u32 emittedElementCount;
    u32 emissionLifetimeTicks;
    u32 accumulator;
    s32 wholeAccumulator;
    u8 pad28[0xec - 0x28];
    u8 *nodeResource;
    EfxElementKindResourcePrefix *elementResource;
    u8 *elementPoolStorage;
    u32 activeElementHead;
    EfxElementPoolLinkPrefix *freeElementHead;
    u32 activeElementTail;
    u8 *sourceElement;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 sequenceAttachmentPlaybackEnabled : 1;
    u8 pad108b : 5;
    u8 suppressNewEmission;
    u8 pad10a;
    s8 contextIndex;
} EfxNodeInitializationStateView;

typedef struct { u8 pad[0xc]; s8 contextIndex; } EfxCommandContextIndexPrefix;

extern EfxNodeInitializationStateView *gEfxCurrentNode;
extern u32 gEfxCurrentInstance;
extern EfxCommandContextIndexPrefix *gEfxCurrentCommandContext;
extern EfxSequenceAttachmentPlaybackView *gEfxCurrentSequenceContext;

extern void EfxNode_ResetState(EfxNodeInitializationStateView *, u32);
extern void *Mem_AllocTailByCategory(u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u32 EfxNode_Update(EfxNodeInitializationStateView *, s32);

/* Allocate o->f14 list nodes of SZ bytes, zero them and link them into a
 * doubly linked list (prev at +0x14, next at +0x18), tagging each with K. */
#define POOL(SZ, K) { \
    u8 *elementPoolBase; \
    elementPoolBase = Mem_AllocTailByCategory(node->elementCapacity * (SZ), 0); \
    if (elementPoolBase == 0) goto fail; \
    MI_CpuFill8(elementPoolBase, 0, node->elementCapacity * (SZ)); \
    node->freeElementHead = (EfxElementPoolLinkPrefix *)elementPoolBase; \
    node->activeElementHead = 0; \
    node->activeElementTail = 0; \
    node->elementPoolStorage = (u8 *)node->freeElementHead; \
    elementIndex = 0; \
    goto c##K; \
b##K: { \
    s32 elementByteOffset; \
    if (elementIndex == 0) { \
        elementByteOffset = elementIndex * (SZ); \
        *(EfxElementPoolLinkPrefix **)(elementPoolBase + elementByteOffset + 0x14) = 0; \
    } else { \
        elementByteOffset = elementIndex * (SZ); \
        *(EfxElementPoolLinkPrefix **)(elementPoolBase + elementByteOffset + 0x14) = (EfxElementPoolLinkPrefix *)(elementPoolBase + (elementIndex - 1) * (SZ)); \
    } \
    if (elementIndex == node->elementCapacity - 1) { \
        *(EfxElementPoolLinkPrefix **)(elementPoolBase + elementByteOffset + 0x18) = 0; \
    } else { \
        *(EfxElementPoolLinkPrefix **)(elementPoolBase + elementByteOffset + 0x18) = (EfxElementPoolLinkPrefix *)(elementPoolBase + (elementIndex + 1) * (SZ)); \
    } \
    *(u8 *)(elementPoolBase + elementByteOffset) = (K); \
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
    node->freeElementHead = (EfxElementPoolLinkPrefix *)elementPoolBase; \
    node->activeElementHead = 0; \
    node->activeElementTail = 0; \
    node->elementPoolStorage = (u8 *)node->freeElementHead; \
    elementIndex = 0; \
    goto c##K; \
b##K: \
    if (elementIndex == 0) { \
        *(EfxElementPoolLinkPrefix **)(elementPoolBase + elementIndex * (SZ) + 0x14) = 0; \
    } else { \
        *(EfxElementPoolLinkPrefix **)(elementPoolBase + elementIndex * (SZ) + 0x14) = (EfxElementPoolLinkPrefix *)(elementPoolBase + (elementIndex - 1) * (SZ)); \
    } \
    if (elementIndex == node->elementCapacity - 1) { \
        *(EfxElementPoolLinkPrefix **)(elementPoolBase + elementIndex * (SZ) + 0x18) = 0; \
    } else { \
        *(EfxElementPoolLinkPrefix **)(elementPoolBase + elementIndex * (SZ) + 0x18) = (EfxElementPoolLinkPrefix *)(elementPoolBase + (elementIndex + 1) * (SZ)); \
    } \
    *(u8 *)(elementPoolBase + elementIndex * (SZ)) = (K); \
    elementIndex++; \
c##K: \
    if (elementIndex < node->elementCapacity) goto b##K; \
    } \
    break

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_lifetimes off
u32 EfxNode_Initialize(EfxNodeInitializationStateView *node, u8 *nodeResource, EfxElementKindResourcePrefix *elementResource, u32 emissionLifetimeTicks, u32 initialAccumulator, u32 compoundKey, u32 commandEntryId, u8 *sourceElement)
{
    s32 elementIndex;

    gEfxCurrentNode = node;
    EfxNode_ResetState(node, node->f0d);
    node->owningInstanceAddress = gEfxCurrentInstance;
    node->compoundKey = compoundKey;
    node->commandEntryId = commandEntryId;
    node->elementCapacity = *(u16 *)(nodeResource + 0x252);
    node->resourceId = *(u16 *)(nodeResource + 0x220);
    node->nodeResource = nodeResource;
    node->sourceElement = sourceElement;
    node->f0c = 1;
    node->wholeAccumulator = 0;
    node->accumulator = initialAccumulator;
    node->emissionLifetimeTicks = emissionLifetimeTicks;
    node->elementResource = elementResource;
    if (sourceElement != 0) {
        node->contextIndex = *(s8 *)(*(u8 **)(node->sourceElement + 4) + 0x10b);
    } else {
        node->contextIndex = gEfxCurrentCommandContext->contextIndex;
        node->sequenceAttachmentPlaybackEnabled = gEfxCurrentSequenceContext->attachmentPlaybackEnabled;
    }
    switch (elementResource->elementKind) {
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
