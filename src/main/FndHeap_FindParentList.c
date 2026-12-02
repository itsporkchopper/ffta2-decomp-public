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

extern List gFndHeapRootList;
extern Node *FndHeap_FindDeepestContainingHeap(List *heapList, u32 addr);

List *FndHeap_FindParentList(u32 addr)
{
    List *l = &gFndHeapRootList;
    Node *n = FndHeap_FindDeepestContainingHeap(l, addr);

    if (n != 0) {
        l = &n->sub;
    }
    return l;
}
