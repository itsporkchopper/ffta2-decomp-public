#include "types.h"
extern void func_020d3a80(s32);
s32 func_0209d324(void *o, u8 *p)
{
    func_020d3a80((s16)(p[2] | (p[3] << 8)));
    return 0x10;
}
