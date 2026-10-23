#include "types.h"
extern const char data_0211c554[];
extern void func_01ff9218(void *, const char *, ...);
extern void func_0206d8f4(s32 a);
s32 func_02069508(void *self)
{
    s32 a;
    func_01ff9218(self, data_0211c554, &a);
    func_0206d8f4(a);
    return 2;
}
