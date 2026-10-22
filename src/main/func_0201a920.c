#pragma opt_propagation off
#include "types.h"

typedef struct {
    u8 *head;
    u8 *tail;
    u16 count;
    u16 offset;
} List;

typedef struct {
    u32 group : 8;
    u32 rest : 24;
} Flags;

typedef struct Node {
    u32 f0;
    u32 prev;
    u32 next;
    List sub;
    u32 start;
    u32 end;
    Flags flags;
} Node;

extern u32 data_02121998;
extern List data_0212199c;
extern void func_0201a6b8(List *l, u16 offset);
extern List *func_0201a8f8(Node *n);
extern void func_0201a6fc(List *l, Node *n);

void func_0201a920(Node *n, u32 id, u32 start, u32 end, u16 group)
{
    u32 v = 0;

    n->f0 = id;
    n->start = start;
    v = (v & ~0xff) | (group & 0xff);
    n->end = end;
    *(u32 *)&n->flags = v;
    func_0201a6b8(&n->sub, 4);
    if (data_02121998 == 0) {
        func_0201a6b8(&data_0212199c, 4);
        data_02121998 = 1;
    }
    func_0201a6fc(func_0201a8f8(n), n);
}
