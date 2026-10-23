#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 a; u32 sz; } N;

N *func_02086304(u32 a, N *n)
{
    goto cond;
body:
    if (a == n->a) {
        return n;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
