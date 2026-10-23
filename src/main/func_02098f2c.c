#include "types.h"

extern s32 func_0209179c(s32);
extern void func_02042588(void);

s32 func_02098f2c(s32 a)
{
    if (func_0209179c(a) == 0) return 0;
    func_02042588();
    return 1;
}
