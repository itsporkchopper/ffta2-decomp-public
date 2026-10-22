#include "types.h"

typedef struct Node {
    u8 pad0[0xe0];
    u8 *d;
    u8 pad1[4];
    struct Node *next;
    u8 pad2[8];
    u16 h;
} Node;
typedef struct { Node *first; } G;
extern G *data_02128b60;

Node *func_020290b4(u32 a, u32 b)
{
    Node *n = data_02128b60->first;
    goto cond;
body:
    {
        Node *next = n->next;
        if (n->h == a && *(u16 *)(n->d + 0x9c) == b) return n;
        n = next;
    }
cond:
    if (n != 0) goto body;
    return 0;
}
