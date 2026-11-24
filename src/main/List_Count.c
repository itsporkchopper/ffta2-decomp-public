#include "types.h"

typedef struct N {
    struct N *next;
} N;

s32 List_Count(N *node)
{
    s32 count = 0;
    while (node != 0) {
        node = node->next;
        count++;
    }
    return count;
}
