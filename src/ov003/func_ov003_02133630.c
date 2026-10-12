#include "types.h"
extern u8 *data_ov003_0213f0a0;
extern void func_020b274c(u32 a, u32 b);
extern void func_020ca724(u8 *a, u32 b);
void func_ov003_02133630(u32 a)
{
    func_020b274c(*(u32 *)(data_ov003_0213f0a0 + 0x174), a);
    func_020ca724(*(u8 **)(data_ov003_0213f0a0 + 0x174) + 0x7c, a & 0xff);
}
