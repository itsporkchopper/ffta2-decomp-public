#include "types.h"
extern void func_02029ee4(u8 *a, u8 *b, u8 *c, u32 d);
void func_02029c8c(u8 *self, u32 x)
{
    func_02029ee4(*(u8 **)(self + 0xe0) + 0x130, self, self + 0x148, x);
}
