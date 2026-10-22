#include "types.h"

extern void func_02028824(void *n, void *a);

typedef struct Node {
    u8 pad0[0xe8];
    struct Node *next;
    u8 pad1[0xd];
    u8 f : 1;
} Node;
typedef struct { Node *first; } G;
extern G *data_02128b60;

#pragma opt_lifetimes off
void func_02029310(void *a)
{
    Node *n;
    Node *next;
    n = data_02128b60->first;
    goto c1;
b1:
    next = n->next;
    n->f = 0;
    n = next;
c1:
    if (n != 0) goto b1;
    n = data_02128b60->first;
    goto c2;
b2:
    next = n->next;
    if (n->f == 0) func_02028824(n, a);
    n = next;
c2:
    if (n != 0) goto b2;
}
