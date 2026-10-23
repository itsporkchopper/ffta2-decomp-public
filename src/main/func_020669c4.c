#include "types.h"
extern u8 func_020b5424(u32 a, u32 b);
extern u32 func_020b58a8(void);
u32 func_020669c4(u32 a)
{
    u8 r = func_020b5424(a, 0x44);
    if (r == 0)
        return 0;
    return func_020b58a8();
}
