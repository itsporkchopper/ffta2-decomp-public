#include "types.h"
typedef struct Node Node;
struct Node { Node *next; };
extern void func_ov004_02133388(u8 *a, Node *b);
void func_ov004_02133440(u8 *a) {
    Node *n = *(Node **)(a + 0xa000 + 0x4d8);
    goto cond;
body:
    func_ov004_02133388(a, n);
    n = n->next;
cond:
    if (n != 0) goto body;
}
