#include "types.h"

typedef struct O {
    u32 f0;
    struct O *parent;
    struct O *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x78 - 0x1a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 pad8 : 2;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} O;

void func_020b1ef4(O *n, O *c)
{
    s32 i, m;

    if (n == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    if (c != n->child[i]) goto next;
    goto chk;
shift:
    n->child[i] = n->child[i + 1];
    i++;
chk:
    m = n->count - 1;
    if (i < m) goto shift;
    n->child[m] = 0;
    n->count = n->count - 1;
    return;
next:
    i++;
cond:
    if (i < ((volatile O *)n)->count) goto body;
}
