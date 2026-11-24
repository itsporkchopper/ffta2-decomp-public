#include "types.h"

typedef struct N {
    u32 f0;
    u32 f4;
    struct N *f8;
} N;

void PMi_AppendList(N **h, N *n)
{
    N *p;
    N *q;
    if (h == 0) {
        return;
    }
    p = *h;
    if (p == 0) {
        n->f8 = 0;
        *h = n;
        return;
    }
    q = p->f8;
    while (q != 0) {
        p = q;
        q = q->f8;
    }
    n->f8 = q;
    p->f8 = n;
}
