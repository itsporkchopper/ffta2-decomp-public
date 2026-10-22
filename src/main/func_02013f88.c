#include "types.h"

extern u32 data_0211bd2c;

u32 func_02013f88(void)
{
    data_0211bd2c = data_0211bd2c * 0x41c64e6d + 0x3039;
    return (data_0211bd2c >> 16) & 0x7fff;
}
