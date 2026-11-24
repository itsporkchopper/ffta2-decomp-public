#include "types.h"

typedef struct N {
    struct N *next;
    struct N *prev;
} N;

N *List_Append(N *head, N *node)
{
    N *tail;
    if (head == 0) {
        return node;
    }
    tail = head;
    while (tail->next != 0) {
        tail = tail->next;
    }
    tail->next = node;
    node->prev = tail;
    return head;
}
