#include "types.h"
extern const char data_0211c528[];
extern void func_01ff9218(void *, const char *, ...);
extern void func_0206eb8c(s32 a);
s32 func_020691c4(void *self)
{
    s32 a;
    func_01ff9218(self, data_0211c528, &a);
    func_0206eb8c(a);
    return 2;
}
