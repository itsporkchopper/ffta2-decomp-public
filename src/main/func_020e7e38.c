#include "types.h"

typedef struct N { u32 f0; struct N *next; void *f8; } N;
extern struct { u32 pad[2]; N *head; } data_021316e0;
extern void func_0201dcf4(void *p);
extern void func_0201dd54(void *p);

void func_020e7e38(s32 a)
{
    N *n = data_021316e0.head;
    goto cond;
body:
    if (a != 0 && n->f8 != 0) {
        func_0201dcf4(n->f8);
    } else if (a == 0 && n->f8 != 0) {
        func_0201dd54(n->f8);
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
