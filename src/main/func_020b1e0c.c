#include "types.h"

typedef struct N {
    u8 pad0[4];
    struct N *parent;
    struct N *child[4];
    u8 count;
    u8 idx;
} N;

N *func_020b1e0c(N *n, N **out)
{
    N *c;

    if (n == 0 || out == 0) {
        return 0;
    }
    *out = 0;
top:
    if (n->idx >= n->count) {
        n->idx = 0;
        *out = n;
        n = n->parent;
        if (n == 0) {
            *out = 0;
            return n;
        }
        n->idx++;
        return n;
    }
    c = n->child[n->idx];
    if (c == 0 || c->count == 0) {
        *out = c;
        n->idx++;
        return n;
    }
    n = c;
    goto top;
}
