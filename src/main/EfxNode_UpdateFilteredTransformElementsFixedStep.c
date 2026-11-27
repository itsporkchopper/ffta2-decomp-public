#include "types.h"

typedef struct EfxFilteredNodeTransformResourceView { u8 pad[0x223]; u8 attachmentTransformMode; u8 pad2[2]; u16 transformResourceId; } EfxFilteredNodeTransformResourceView;
typedef struct EfxFilteredAttachedPathResourceView { u8 pad[0x9e]; u8 pathKind; u8 pad2[0xe8 - 0x9f]; u8 attachmentKind; } EfxFilteredAttachedPathResourceView;
typedef struct EfxFilteredTransformResourcePointerView { u8 pad[0xe0]; EfxFilteredAttachedPathResourceView *resource; } EfxFilteredTransformResourcePointerView;
typedef struct EfxFilteredElementKindPrefixView { u8 pad[0x44]; u8 elementKind; } EfxFilteredElementKindPrefixView;
typedef struct EfxFilteredNodeAccessView { struct EfxFilteredNodeAccessView *prev; struct EfxFilteredNodeAccessView *next; u8 pad[8]; s32 compoundKey; u8 pad2[0xec - 0x14]; EfxFilteredNodeTransformResourceView *nodeResource; EfxFilteredElementKindPrefixView *elementResource; } EfxFilteredNodeAccessView;
typedef struct EfxFilteredNodeContextListView { s32 f0; EfxFilteredNodeAccessView *head; EfxFilteredNodeAccessView *tail; } EfxFilteredNodeContextListView;
extern EfxFilteredNodeContextListView *gEfxCurrentNodeContext;
extern EfxFilteredNodeAccessView *gEfxCurrentNode;
extern EfxFilteredTransformResourcePointerView *EfxTransform_Find(s32 compoundKey, s32 transformResourceId);
extern void EfxNode_UpdateElementsFixedStep(EfxFilteredNodeAccessView *node);

void EfxNode_UpdateFilteredTransformElementsFixedStep(void)
{
    EfxFilteredNodeAccessView *node = gEfxCurrentNodeContext->head;
    EfxFilteredNodeAccessView *nextNode;
    EfxFilteredTransformResourcePointerView *transform;
    EfxFilteredAttachedPathResourceView *transformResource;
    goto c;
b:
    nextNode = node->next;
    if (node->nodeResource->attachmentTransformMode == 2) {
        transform = EfxTransform_Find(node->compoundKey, node->nodeResource->transformResourceId);
        if (transform != 0) {
            transformResource = transform->resource;
            if (transformResource->pathKind == 0 && (transformResource->attachmentKind == 0xb || transformResource->attachmentKind == 0x12) && node->elementResource->elementKind == 0x40) {
                gEfxCurrentNode = node;
                EfxNode_UpdateElementsFixedStep(node);
            }
        }
    }
    node = nextNode;
c:
    if (node != 0) goto b;
}
