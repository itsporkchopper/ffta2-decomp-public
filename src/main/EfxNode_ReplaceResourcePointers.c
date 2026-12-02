#include "types.h"

#include "efx_element.h"
#include "efx_node.h"

void EfxNode_ReplaceResourcePointers(void *oldResource, void *newResource)
{
    EfxNode *node = gEfxCurrentNodeContext->head;
    EfxNode *nextNode;
    EfxElement *element;
    goto c;
bb:
    nextNode = node->next;
    if (node->nodeResource == oldResource) node->nodeResource = newResource;
    if (node->elementResource == oldResource) node->elementResource = newResource;
    element = node->activeHead;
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
