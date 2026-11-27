#include "types.h"
extern u8 *func_020e8cdc(void *h);
u8 *Graphics_GetDisplayResourceNode(void *h, u32 i)
{
    if (i == 0xffff) return 0;
    return func_020e8cdc(h) + i * 0x3c;
}
