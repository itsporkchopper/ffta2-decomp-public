#include "types.h"

typedef struct N {
    u8 pad0[4];
    struct N *parent;
    struct N *child[4];
    u8 count;
    u8 idx;
} N;

N *func_020b1d90(N *n, N **out)
{
    N *c;

    if (n == 0 || out == 0) {
        return 0;
    }
    *out = 0;
    goto cond;
reset:
    n->idx = 0;
    n = n->parent;
    if (n == 0) {
        return 0;
    }
    n->idx++;
cond:
    if (n->idx >= n->count) goto reset;
    c = n->child[n->idx];
    *out = c;
    if (c != 0 && c->count != 0) {
        return c;
    }
    n->idx++;
    return n;
}
