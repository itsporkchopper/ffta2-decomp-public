#include "types.h"

typedef struct N { struct N *prev; struct N *next; } N;

void func_020858ac(N *n, N **head)
{
    if (n == *head) {
        if (n->next == 0) {
            *head = 0;
        } else {
            n->next->prev = 0;
            *head = n->next;
        }
    } else {
        if (n->next == 0) {
            n->prev->next = 0;
        } else {
            n->prev->next = n->next;
            n->next->prev = n->prev;
        }
    }
    n->prev = 0;
    n->next = 0;
}
