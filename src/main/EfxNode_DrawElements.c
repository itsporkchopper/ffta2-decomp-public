#include "types.h"

#include "efx_element.h"
#include "efx_node.h"

void EfxNode_DrawElements(EfxNode *node)
{
    EfxElement *element = node->activeHead;
    EfxElement *nextInTraversal;
    if (element == 0) return;
    if (node->nodeResource->elementOrderMode == 0) {
        goto c1;
    b1:
        nextInTraversal = element->next;
        EfxElement_DrawByKind(element, node);
        element = nextInTraversal;
    c1:
        if (element != 0) goto b1;
        return;
    }
    element = node->activeTail;
    goto c2;
b2:
    nextInTraversal = element->prev;
    EfxElement_DrawByKind(element, node);
    element = nextInTraversal;
c2:
    if (element != 0) goto b2;
}
