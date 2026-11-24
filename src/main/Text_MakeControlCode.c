#include "types.h"
u8 Text_MakeControlCode(u32 v)
{
    return v | 0xc0;
}
