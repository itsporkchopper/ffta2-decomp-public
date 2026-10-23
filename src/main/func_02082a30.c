#include "types.h"
extern u32 func_020415a0(u32);
void func_02082a30(u8 *self)
{
    *(u32 *)(self + 0xc92c) = func_020415a0(*(u32 *)(self + 0xc92c));
}
