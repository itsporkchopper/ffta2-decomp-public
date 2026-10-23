#include "types.h"
extern void func_02113414(u32, u32, u32, u32);
extern void func_020918a4(void);
s32 func_0209d230(void *o, u8 *p)
{
    func_02113414(p[2], (u16)(p[3] | (p[4] << 8)), (u16)(p[5] | (p[6] << 8)), (u16)(p[7] | (p[8] << 8)));
    func_020918a4();
    return 0x10;
}
