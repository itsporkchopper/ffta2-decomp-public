#include "types.h"

typedef struct Node {
    u8 pad0[0xe0];
    u8 *d;
    u8 pad1[4];
    struct Node *next;
} Node;
typedef struct { Node *first; } G;
extern G *data_02128b60;

void func_02029408(u8 *a, u8 *b)
{
    Node *n = data_02128b60->first;
    Node *next;
    goto cond;
body:
    next = n->next;
    if (n->d == a) n->d = b;
    n = next;
cond:
    if (n != 0) goto body;
}
