#include "types.h"
extern u8 *func_020672ec(void);
extern void func_020adc48(u32);
void func_0206d8f4(u32 a)
{
    *(u32 *)(func_020672ec() + 0xc930) &= ~1;
    if (a != 0) {
        *(u32 *)(func_020672ec() + 0xc930) |= 1;
    }
    func_020adc48((*(u32 *)(func_020672ec() + 0xc930) & 1) != 0);
}
