#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 f8; u32 key; } N;
extern struct { u32 pad[2]; N *head; } data_021316e0;
extern void MenuGraphics_RequestKeyedVisualRemoval(void *n);

BOOL MenuGraphics_RequestKeyedVisualRemovalByKey(u32 a)
{
    N *n = data_021316e0.head;
    goto cond;
body:
    if (a == n->key) {
        MenuGraphics_RequestKeyedVisualRemoval(n);
        return 1;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
