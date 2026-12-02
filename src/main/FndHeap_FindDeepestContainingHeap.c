#include "types.h"

typedef struct {
    u8 *head;
    u8 *tail;
    u16 count;
    u16 offset;
} List;

typedef struct Node {
    u32 signature;
    u32 prev;
    u32 next;
    List childList;
    u32 heapStart;
    u32 heapEnd;
    u32 flags;
} Node;

extern Node *NNS_FndGetNextListObject(List *list, Node *n);

Node *FndHeap_FindDeepestContainingHeap(List *heapList, u32 addr)
{
    Node *heapHead;
    Node *childHeap;

    for (heapHead = NNS_FndGetNextListObject(heapList, 0); heapHead != 0; heapHead = NNS_FndGetNextListObject(heapList, heapHead)) {
        if (heapHead->heapStart <= addr && addr < heapHead->heapEnd) {
            childHeap = FndHeap_FindDeepestContainingHeap(&heapHead->childList, addr);
            if (childHeap == 0) {
                childHeap = heapHead;
            }
            return childHeap;
        }
    }
    return 0;
}
