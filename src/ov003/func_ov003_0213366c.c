#include "types.h"
extern u8 *gWorldMap;
extern void func_020b274c(u32 a, u32 b);
void func_ov003_0213366c(u32 a)
{
    func_020b274c(*(u32 *)(gWorldMap + 0x168), a);
}
