#include "types.h"
extern u8 *data_ov003_0213f0a0;
extern void func_020b274c(u32 a, u32 b);
void func_ov003_0213366c(u32 a)
{
    func_020b274c(*(u32 *)(data_ov003_0213f0a0 + 0x168), a);
}
