#include "types.h"

extern void func_0203a0d0(void *);
extern void func_02030454(void *);

void func_020393a8(void **o)
{
    s32 i = 0;
    s32 z = i;
    goto cond;
body:
    if (o[i + 11] != 0) {
        func_0203a0d0(o[i + 11]);
        func_02030454(o[i + 11]);
        o[i + 11] = (void *)z;
    }
    i++;
cond:
    if (i < 0x10) goto body;
}
