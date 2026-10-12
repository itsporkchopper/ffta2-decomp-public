#include "types.h"
typedef struct Node Node;
struct Node { Node *next; };
extern u8 *data_ov004_0213e0c0;
extern void func_ov004_021337f0(Node *n);
extern void func_0203db14(u8 *a);
extern void func_0203cb3c(u8 *a);
extern void func_0201dcb8(u32 a);
extern void func_0201f188(u8 *a);
void func_ov004_02133668(void) {
    Node *n;
    Node *next;
    if (data_ov004_0213e0c0 == 0) return;
    n = *(Node **)(data_ov004_0213e0c0 + 0xa000 + 0x4d8);
    goto cond;
body:
    next = n->next;
    func_ov004_021337f0(n);
    n = next;
cond:
    if (n != 0) goto body;
    func_0203db14(data_ov004_0213e0c0 + 0x1ec + 0x3c00);
    func_0203cb3c(data_ov004_0213e0c0);
    func_0201dcb8(*(u32 *)(data_ov004_0213e0c0 + 0xa000 + 0x4dc));
    func_0201dcb8(*(u32 *)(data_ov004_0213e0c0 + 0xa000 + 0x4e0));
    func_0201f188(data_ov004_0213e0c0);
    data_ov004_0213e0c0 = 0;
}
