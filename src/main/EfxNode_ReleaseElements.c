#include "types.h"

typedef struct L { u8 pad[0xf4]; u8 *elementPool; void *activeElements; } L;
extern void EfxElement_Release(void *a, L *l);

void EfxNode_ReleaseElements(L *node)
{
    if (node->elementPool == 0) return;
    switch (*node->elementPool) {
    case 0xd:
    case 0xe:
    case 0x10:
    case 0xd2:
    case 0xd4:
    case 0xd5:
    case 0xd6:
        goto c;
    b:
        EfxElement_Release(node->activeElements, node);
    c:
        if (node->activeElements != 0) goto b;
        break;
    default:
        return;
    }
}
