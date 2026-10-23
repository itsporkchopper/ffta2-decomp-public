#include "types.h"
extern void *data_02131178[8];
BOOL func_020ca97c(void *p)
{
    s32 i;
    if (p == 0) return 0;
    i = 0;
    goto cond;
body:
    if (p == data_02131178[i]) return 1;
    i++;
cond:
    if (i < 8) goto body;
    return 0;
}
