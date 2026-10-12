#include "types.h"
extern u8 *data_ov004_0213e0c8[];
s32 func_ov004_021365fc(s32 a)
{
    if (a == 0) return -1;
    return (a * *(s32 *)(data_ov004_0213e0c8[2] + 0x64)) / 100;
}
