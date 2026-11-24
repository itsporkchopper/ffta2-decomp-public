#include "types.h"
BOOL Text_IsControlCode(u32 v)
{
    return (v & 0xc0) == 0xc0;
}
