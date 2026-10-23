#include "types.h"
typedef struct N { struct N *next; u8 p[0xc]; u32 f10; } N;
typedef struct { u8 p[0xc]; N *head; } S;
N *func_02049404(S *s, u32 v)
{
    N *n = s->head;
    goto cond;
body:
    if (n->f10 == v) return n;
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
