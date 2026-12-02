#include "types.h"

typedef struct {
    u8 *head;
    u8 *tail;
    u16 count;
    u16 offset;
} List;

extern List *FndHeap_FindParentList(void *n);
extern void NNS_FndRemoveListObject(List *list, void *n);

void NNSi_FndFinalizeHeap(void *n)
{
    NNS_FndRemoveListObject(FndHeap_FindParentList(n), n);
}
