#include "types.h"

extern u32 data_02128014;
extern s32 func_02027de8(u32);

BOOL func_02024ccc(void)
{
    return func_02027de8(data_02128014) == 2;
}
