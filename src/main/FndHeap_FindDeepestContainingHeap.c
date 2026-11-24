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

extern Node *NNS_FndGetNextListObject(List *l, Node *n);

Node *FndHeap_FindDeepestContainingHeap(List *l, u32 addr)
{
    Node *n;
    Node *r;

    for (n = NNS_FndGetNextListObject(l, 0); n != 0; n = NNS_FndGetNextListObject(l, n)) {
        if (n->start <= addr && addr < n->end) {
            r = FndHeap_FindDeepestContainingHeap(&n->sub, addr);
            if (r == 0) {
                r = n;
            }
            return r;
        }
    }
    return 0;
}
