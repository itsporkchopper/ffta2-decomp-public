#include "types.h"

extern void func_020394d0(void *, s32);
extern void func_020392fc(void *);

void func_020393f4(void **o, u8 id)
{
    s32 i = 0;
    goto cond;
body:
    if (o[i + 11] != 0) func_020394d0(o, i);
    i++;
cond:
    if (i < 0x10) goto body;
    func_020392fc(o);
    *(u8 *)o = id;
}
