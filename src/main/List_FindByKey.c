#include "types.h"

typedef struct N {
    struct N *next;
    struct N *prev;
    u32 f8;
    u32 key;
} N;

N *List_FindByKey(N *node, u32 key)
{
    while (node != 0) {
        if (node->key == key) {
            return node;
        }
        node = node->next;
    }
    return 0;
}
