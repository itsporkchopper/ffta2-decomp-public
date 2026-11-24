#include "types.h"
extern u32 List_Append(u32);
void func_02082a30(u8 *self)
{
    *(u32 *)(self + 0xc92c) = List_Append(*(u32 *)(self + 0xc92c));
}
