#include "types.h"
extern u16 *func_020cb3bc();
BOOL func_02048b24(void)
{
    u16 v = *func_020cb3bc();
    s32 f = 1;
    if (v != 0xf && v != 0x10) f = 0;
    return f != 0;
}
