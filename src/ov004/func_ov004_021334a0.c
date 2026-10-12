#include "types.h"
typedef struct Node Node;
struct Node { Node *next; };
typedef struct { u8 pad[0xfa4]; Node *list; u8 pad2[0xc]; u32 v; } S;
extern void func_020400a0(Node *n, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
void func_ov004_021334a0(u8 *a) {
    S *s = (S *)(a + 0x5000);
    Node *n = s->list;
    goto cond;
body:
    func_020400a0(n, 0, 0, s->v, 0, 0, 1);
    n = n->next;
cond:
    if (n != 0) goto body;
}
