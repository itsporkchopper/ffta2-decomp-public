#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211de40[];
extern void func_02041584(s32);
s32 func_020d9f58(void *s)
{
    s32 a;
    func_01ff9218(s, data_0211de40, &a);
    func_02041584(a);
    return 2;
}
