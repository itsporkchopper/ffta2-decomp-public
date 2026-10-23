#include "types.h"

extern void func_020c9f28(void **);

void func_020c9f40(void **p)
{
    goto cond;
body:
    func_020c9f28(p);
cond:
    if (*p != 0) goto body;
}
