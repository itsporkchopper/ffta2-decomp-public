#include "types.h"

typedef struct PowerListNode {
    u32 f0;
    u32 f4;
    struct PowerListNode *next;
} PowerListNode;

void PMi_DeleteList(PowerListNode **listHead, PowerListNode *node)
{
    PowerListNode *cur;
    PowerListNode *prev;
    if (listHead == 0 || (prev = cur = *listHead) == 0) {
        return;
    }
    do {
        if (cur == node) {
            if (cur == prev) {
                *listHead = cur->next;
            } else {
                prev->next = cur->next;
            }
            return;
        }
        prev = cur;
        cur = cur->next;
    } while (cur != 0);
}
