#include "types.h"

typedef struct Node {
    u32 f0;
    struct Node *next;
    u8 f8;
} Node;

extern struct { Node *p0; u32 p4; } data_02127cfc;
extern u8 data_02127cf8[];
extern void func_020858ac(Node *, u8 *);
extern void func_02030454(Node *);
extern void func_020230f4(void);

s32 func_02023118(u8 key)
{
    Node *n;
    Node *m;

    n = data_02127cfc.p0;
    goto c;
b:
    if (n->f8 == key) {
        m = n;
        goto e;
    }
    n = n->next;
c:
    if (n != 0) goto b;
e:
    if (n == 0) return 0;
    func_020858ac(m, data_02127cf8 + 4);
    if (data_02127cfc.p0 == 0) func_020230f4();
    func_02030454(m);
    return 1;
}
