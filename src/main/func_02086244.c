#include "types.h"

typedef struct N { struct N *prev; struct N *next; } N;

extern void func_020858ac(N *, N **);
extern void func_020861ac(void *, N *);

void func_02086244(N **head, void *pool)
{
    N *n = *head;
    N *nx;
    goto cond;
body:
    nx = n->next;
    func_020858ac(n, head);
    func_020861ac(pool, n);
    n = nx;
cond:
    if (n != 0) goto body;
}
