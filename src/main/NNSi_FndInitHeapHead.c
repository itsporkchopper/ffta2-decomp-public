#include "types.h"

typedef struct {
    u8 *head;
    u8 *tail;
    u16 count;
    u16 offset;
} List;

typedef struct {
    u32 options : 8;
    u32 rest : 24;
} Flags;

typedef struct Node {
    u32 signature;
    u32 prev;
    u32 next;
    List childList;
    u32 heapStart;
    u32 heapEnd;
    Flags attribute;
} Node;

extern u32 gFndRootListInitialized;
extern List gFndHeapRootList;
extern void NNS_FndInitList(List *l, u16 offset);
extern List *FndHeap_FindParentList(Node *n);
extern void NNS_FndAppendListObject(List *list, Node *n);

static inline void setopt(Node *n, u16 opt)
{
    *(u32 *)&n->attribute = (*(u32 *)&n->attribute & ~0xff) | (opt & 0xff);
}
void NNSi_FndInitHeapHead(Node *heapHead, u32 signature, u32 heapStart, u32 heapEnd, u16 options)
{
    heapHead->signature = signature;
    heapHead->heapStart = heapStart;
    heapHead->heapEnd = heapEnd;
    *(u32 *)&heapHead->attribute = 0;
    setopt(heapHead, options);
    NNS_FndInitList(&heapHead->childList, 4);
    if (gFndRootListInitialized == 0) {
        NNS_FndInitList(&gFndHeapRootList, 4);
        gFndRootListInitialized = 1;
    }
    NNS_FndAppendListObject(FndHeap_FindParentList(heapHead), heapHead);
}