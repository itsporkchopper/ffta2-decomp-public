#include "types.h"

typedef struct N {
    struct N *next;
    struct N *prev;
} N;

N *List_Prepend(N *head, N *node)
{
    if (head != 0) {
        node->next = head;
        head->prev = node;
    }
    return node;
}
