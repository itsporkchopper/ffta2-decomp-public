#include "types.h"

extern void func_02030454(void *p);

typedef struct Node {
    u8 pad0[0xe4];
    struct Node *prev;
    struct Node *next;
    u8 pad1[8];
    u16 h;
    s8 b;
} Node;
typedef struct { Node *first; Node *last; } G;
extern G *data_02128b60;

void func_020290fc(u32 a, s32 b)
{
    Node *n = data_02128b60->first;
    Node *next;
    goto cond;
body:
    next = n->next;
    if (n->h == a && n->b == b) {
        if (n->prev != 0) n->prev->next = next;
        else data_02128b60->first = next;
        if (next != 0) next->prev = n->prev;
        else data_02128b60->last = n->prev;
        func_02030454(n);
    }
    n = next;
cond:
    if (n != 0) goto body;
}
