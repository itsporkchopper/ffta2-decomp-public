#include "types.h"
extern void func_02009594(void *, u32, u32);
void func_02082a98(u8 *self)
{
    func_02009594(self + 0xc4f4, 0, 0x90);
    *(u32 *)(self + 0xc92c) = 0;
}
