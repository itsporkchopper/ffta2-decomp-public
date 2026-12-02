#include "types.h"

#include "efx_element.h"
#include "efx_node.h"
extern void EfxElement_UpdateByKind(EfxElement *, EfxNode *, u32);

void EfxNode_UpdateElementsFixedStep(EfxNode *node)
{
    EfxElement *element;
    EfxElement *nextElement;
    if (node->nodeResource == 0 || (element = node->activeHead) == 0) return;
    goto cond;
body:
    nextElement = element->next;
    EfxElement_UpdateByKind(element, node, 0x2000);
    element = nextElement;
cond:
    if (element != 0) goto body;
}
