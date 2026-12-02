#include "types.h"

#include "efx_element.h"
#include "efx_node.h"

u32 EfxNode_ContainsElement(EfxNode *node, EfxElement *targetElement)
{
    EfxElement *element;
    if (node == 0) return 0;
    element = node->activeHead;
    goto c;
b:
    if (element == targetElement) return 1;
    element = element->next;
c:
    if (element != 0) goto b;
    return 0;
}
