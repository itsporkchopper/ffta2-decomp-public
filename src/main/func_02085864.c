#include "types.h"

typedef struct N { struct N *prev; struct N *next; } N;

void func_02085864(N *n, N **head)
{
    N *p = *head;
    if (p == 0) {
        *head = n;
        n->prev = 0;
        (*head)->next = 0;
        return;
    }
    goto cond;
body:
    p = p->next;
cond:
    if (p->next != 0) goto body;
    p->next = n;
    n->prev = p;
    n->next = 0;
}
