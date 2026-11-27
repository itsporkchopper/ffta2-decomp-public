#include "types.h"

extern void *List_Remove(void *);

void List_RemoveAndUpdateHead(void **p)
{
    *p = List_Remove(*p);
}
