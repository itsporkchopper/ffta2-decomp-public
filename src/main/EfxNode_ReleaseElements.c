#include "types.h"
#include "efx_element.h"
#include "efx_node.h"
extern void EfxElement_Release(EfxElement *element, EfxNode *node);

void EfxNode_ReleaseElements(EfxNode *node)
{
    if (node->elementPool == 0) return;
    switch (node->elementPool->kind) {
    case 0xd:
    case 0xe:
    case 0x10:
    case 0xd2:
    case 0xd4:
    case 0xd5:
    case 0xd6:
        goto c;
    b:
        EfxElement_Release(node->activeHead, node);
    c:
        if (node->activeHead != 0) goto b;
        break;
    default:
        return;
    }
}
