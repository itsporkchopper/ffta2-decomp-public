#include "types.h"

typedef struct EfxResourceReplacementElementPrefixView { u8 pad0[0xc]; s32 nodeResource; s32 elementResource; u8 pad1[4]; struct EfxResourceReplacementElementPrefixView *next; } EfxResourceReplacementElementPrefixView;
typedef struct EfxResourceReplacementNodePrefixView { struct EfxResourceReplacementNodePrefixView *prev; struct EfxResourceReplacementNodePrefixView *next; u8 pad[0xec - 8]; s32 nodeResource; s32 elementResource; u8 pad2[4]; EfxResourceReplacementElementPrefixView *activeElementHead; } EfxResourceReplacementNodePrefixView;
typedef struct EfxResourceReplacementContextPrefixView { s32 nodeUpdateTickCounter; EfxResourceReplacementNodePrefixView *nodeHead; EfxResourceReplacementNodePrefixView *nodeTail; } EfxResourceReplacementContextPrefixView;
extern EfxResourceReplacementContextPrefixView *gEfxCurrentNodeContext;

void EfxNode_ReplaceResourcePointers(s32 oldResource, s32 newResource)
{
    EfxResourceReplacementNodePrefixView *node = gEfxCurrentNodeContext->nodeHead;
    EfxResourceReplacementNodePrefixView *nextNode;
    EfxResourceReplacementElementPrefixView *element;
    goto c;
bb:
    nextNode = node->next;
    if (node->nodeResource == oldResource) node->nodeResource = newResource;
    if (node->elementResource == oldResource) node->elementResource = newResource;
    element = node->activeElementHead;
    goto c2;
b2:
    if (element->nodeResource == oldResource) {
        element->nodeResource = newResource;
    } else if (element->elementResource == oldResource) {
        element->elementResource = newResource;
    }
    element = element->next;
c2:
    if (element != 0) goto b2;
    node = nextNode;
c:
    if (node != 0) goto bb;
}
