#include "types.h"

extern s32 func_020f00f8(void);
extern void func_02091a9c(void);

s32 func_02113908(void)
{
    s32 r = func_020f00f8();
    func_02091a9c();
    return r;
}
