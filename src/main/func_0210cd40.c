#include "types.h"

extern s32 ItemSelect_IsClosed(void *p);
extern void func_0210cd2c(void *p);

s32 func_0210cd40(void *p)
{
    if (p == 0) return 0;
    if (ItemSelect_IsClosed(p) == 0) return (s32)p;
    func_0210cd2c(p);
    return 0;
}
