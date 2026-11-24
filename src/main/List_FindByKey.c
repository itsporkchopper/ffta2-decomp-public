#include "types.h"

typedef struct N {
    struct N *next;
    struct N *prev;
    u32 f8;
    u32 fc;
} N;

N *List_FindByKey(N *n, u32 v)
{
    while (n != 0) {
        if (n->fc == v) {
            return n;
        }
        n = n->next;
    }
    return 0;
}
