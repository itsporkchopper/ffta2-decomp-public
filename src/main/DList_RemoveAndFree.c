#include "types.h"

extern void DList_Remove(void *, void *);
extern void Mem_FreeThunk(void *);

void DList_RemoveAndFree(void *n, void *head)
{
    DList_Remove(n, head);
    Mem_FreeThunk(n);
}
