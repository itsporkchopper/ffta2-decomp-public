#include "types.h"
extern const char data_0211c54c[];
extern void func_01ff9218(void *, const char *, ...);
extern void func_020479fc(s32 a, s32 b);
s32 func_020694ac(void *self)
{
    s32 a;
    func_01ff9218(self, data_0211c54c, &a);
    func_020479fc(a, 1);
    return 2;
}
