#include "types.h"
extern void func_020d0c78(u32, u32);
s32 func_0209d2fc(void *o, u8 *p)
{
    func_020d0c78((u16)(p[2] | (p[3] << 8)), p[4]);
    return 0x10;
}
