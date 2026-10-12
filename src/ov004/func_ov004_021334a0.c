#include "types.h"
typedef struct Node Node;
struct Node { Node *next; };
extern void func_020400a0(Node *n, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
void func_ov004_021334a0(u8 *a) {
    u8 *p = a + 0x5000;
    Node *n = *(Node **)(p + 0xfa4);
    u32 one = 1;
    u32 zero = 0;
    goto cond;
body:
    func_020400a0(n, zero, zero, *(u32 *)(p + 0xfb4), zero, zero, one);
    n = n->next;
cond:
    if (n != 0) goto body;
}
