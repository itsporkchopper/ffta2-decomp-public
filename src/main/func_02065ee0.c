#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
BOOL func_02065ee0(u32 a)
{
    return Unit_GetProperty(a, 6) == 0x85;
}
