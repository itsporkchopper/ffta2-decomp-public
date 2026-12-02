#include "types.h"

typedef struct PowerListNode {
    u32 f0;
    u32 f4;
    struct PowerListNode *next;
} PowerListNode;

void PMi_AppendList(PowerListNode **listHead, PowerListNode *node)
{
    PowerListNode *tail;
    PowerListNode *following;
    if (listHead == 0) {
        return;
    }
    tail = *listHead;
    if (tail == 0) {
        node->next = 0;
        *listHead = node;
        return;
    }
    following = tail->next;
    while (following != 0) {
        tail = following;
        following = following->next;
    }
    node->next = following;
    tail->next = node;
}
