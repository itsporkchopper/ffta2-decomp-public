#include "types.h"

typedef struct N {
    u32 f0;
    struct N *next;
} N;

extern void func_020858ac(N *, N *);
extern void func_02030454(N *);

void func_02021458(N *head)
{
    N *p = (N *)head->f0;
    N *next;

    goto cond;
body:
    next = p->next;
    func_020858ac(p, head);
    func_02030454(p);
    p = next;
cond:
    if (p != 0) goto body;
}
