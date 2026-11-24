#include "types.h"

typedef struct N { u8 pad[0x18]; struct N *next; } N;
typedef struct O { u8 pad[0xf8]; N *list; } O;

u32 EfxNode_ContainsElement(O *node, N *targetElement)
{
    N *element;
    if (node == 0) return 0;
    element = node->list;
    goto c;
b:
    if (element == targetElement) return 1;
    element = element->next;
c:
    if (element != 0) goto b;
    return 0;
}
