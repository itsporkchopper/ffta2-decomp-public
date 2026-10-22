#include "types.h"

extern void func_020285c4(void *self, s32 a);
extern void func_02029d68(void *p, s32 a);

void *func_0202943c(u8 *self, s32 a)
{
    func_020285c4(self, a);
    func_02029d68(self + 0xac, a);
    return self + 0x130;
}
