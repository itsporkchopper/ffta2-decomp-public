#include "types.h"

typedef struct PowerListNode {
    struct PowerListNode *f0;
    u32 f4;
    struct PowerListNode *next;
} PowerListNode;

void PMi_PrependList(PowerListNode **listHead, PowerListNode *node)
{
    if (listHead != 0) {
        node->next = *listHead;
        *listHead = node;
    }
}
