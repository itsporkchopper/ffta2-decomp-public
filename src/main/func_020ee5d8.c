#include "types.h"
extern u32 func_020415d8(u32);
void func_020ee5d8(u8 *p)
{
    *(u32 *)(p + 0x6ac) = func_020415d8(*(u32 *)(p + 0x6ac));
}
