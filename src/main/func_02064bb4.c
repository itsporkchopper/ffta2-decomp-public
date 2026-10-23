#include "types.h"
extern u8 *func_020b5424(u32, u32);
u32 func_02064bb4(u32 a)
{
    return func_020b5424(a, 0x45)[1] == 4;
}
