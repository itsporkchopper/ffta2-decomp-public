#include "types.h"

typedef struct N { u8 pad0[0xc]; s32 f0c; s32 f10; u8 pad1[4]; struct N *next; } N;
typedef struct L { struct L *prev; struct L *next; u8 pad[0xec - 8]; s32 nodeResource; s32 elementResource; u8 pad2[4]; N *ff8; } L;
typedef struct G { s32 f0; L *head; L *tail; } G;
extern G *gEfxCurrentNodeContext;

void EfxNode_ReplaceResourcePointers(s32 oldResource, s32 newResource)
{
    L *node = gEfxCurrentNodeContext->head;
    L *nextNode;
    N *element;
    goto c;
bb:
    nextNode = node->next;
    if (node->nodeResource == oldResource) node->nodeResource = newResource;
    if (node->elementResource == oldResource) node->elementResource = newResource;
    element = node->ff8;
    goto c2;
b2:
    if (element->f0c == oldResource) {
        element->f0c = newResource;
    } else if (element->f10 == oldResource) {
        element->f10 = newResource;
    }
    element = element->next;
c2:
    if (element != 0) goto b2;
    node = nextNode;
c:
    if (node != 0) goto bb;
}
