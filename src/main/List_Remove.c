#include "types.h"

typedef struct N {
    struct N *next;
    struct N *prev;
} N;

N *List_Remove(N *head, N *node)
{
    N *prev = node->prev;
    if (head == node) {
        head = head->next;
    }
    if (prev != 0) {
        prev->next = node->next;
    }
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
    node->next = 0;
    node->prev = 0;
    return head;
}
