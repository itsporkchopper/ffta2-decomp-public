#include "types.h"
extern const char data_0211c5a4[];
extern void func_01ff9218(void *, const char *, ...);
extern void func_020479fc(s32 a, s32 b);
s32 func_0206a040(void *self)
{
    s32 a;
    func_01ff9218(self, data_0211c5a4, &a);
    func_020479fc(a, 0);
    return 2;
}
