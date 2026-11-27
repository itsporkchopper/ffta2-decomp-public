#include "types.h"

extern void List_RemoveAndUpdateHead(void **);

int func_020c9f40(void **p)
{
    goto cond;
body:
    List_RemoveAndUpdateHead(p);
cond:
    if (*p != 0) goto body;
}
