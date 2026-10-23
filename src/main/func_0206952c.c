#include "types.h"
extern const char data_0211c558[];
extern void func_01ff9218(void *, const char *, ...);
extern void func_020adc48(s32 a);
s32 func_0206952c(void *self)
{
    s32 a;
    func_01ff9218(self, data_0211c558, &a);
    func_020adc48(a != 0);
    return 2;
}
