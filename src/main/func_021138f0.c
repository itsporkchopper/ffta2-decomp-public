#include "types.h"

extern s32 func_020f00d4(void);
extern void func_02091a9c(void);

s32 func_021138f0(void)
{
    s32 r = func_020f00d4();
    func_02091a9c();
    return r;
}
