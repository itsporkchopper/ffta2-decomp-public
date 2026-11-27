#include "types.h"

extern void List_RemoveAndUpdateHead(void **);

int List_RemoveAllAndUpdateHead(void **p)
{
    goto cond;
body:
    List_RemoveAndUpdateHead(p);
cond:
    if (*p != 0) goto body;
}
