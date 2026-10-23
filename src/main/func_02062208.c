#include "types.h"
extern u8 *func_020b5424(s32 a, s32 b);
BOOL func_02062208(s32 a)
{
    return func_020b5424(a, 0x45)[1] == 2;
}
