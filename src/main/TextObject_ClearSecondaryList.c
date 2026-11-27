#include "types.h"

typedef struct N { u8 pad0[4]; struct N *next; } N;
typedef struct { N *head; N *head2; u8 c8; u8 c9; } L;
extern L gTextObjectLists;
extern u8 gTextObjectSecondaryHeadCountsAndSequenceStorage[];
extern void DList_RemoveAndFree(N *n, void *l);

void TextObject_ClearSecondaryList(void)
{
    N *n;
    u8 *q = gTextObjectSecondaryHeadCountsAndSequenceStorage;
    L *l = &gTextObjectLists;
    N *nx;
    n = l->head2;
    goto cond;
body:
    nx = n->next;
    DList_RemoveAndFree(n, q);
    l->c9--;
    n = nx;
cond:
    if (n != 0) goto body;
}
