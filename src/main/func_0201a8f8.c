#include "types.h"

typedef struct {
    u8 *head;
    u8 *tail;
    u16 count;
    u16 offset;
} List;

typedef struct Node {
    u32 f0;
    u32 prev;
    u32 next;
    List sub;
    u32 start;
    u32 end;
    u32 flags;
} Node;

extern List data_0212199c;
extern Node *func_0201a890(List *l, u32 addr);

List *func_0201a8f8(u32 addr)
{
    List *l = &data_0212199c;
    Node *n = func_0201a890(l, addr);

    if (n != 0) {
        l = &n->sub;
    }
    return l;
}
