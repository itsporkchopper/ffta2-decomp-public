#include "types.h"
extern u32 List_Prepend(u32);
void func_020ee5d8(u8 *p)
{
    *(u32 *)(p + 0x6ac) = List_Prepend(*(u32 *)(p + 0x6ac));
}
