#include "types.h"

typedef struct PowerListNode {
    void (*callback)(u32);
    u32 callbackArg;
    struct PowerListNode *next;
} PowerListNode;

void PMi_ExecuteList(PowerListNode *node)
{
    if (node == 0) {
        return;
    }
    do {
        node->callback(node->callbackArg);
        node = node->next;
    } while (node != 0);
}
