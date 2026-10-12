#include "types.h"
extern u8 *data_ov003_0213f0a0;
extern void func_ov003_0213366c(u32 a);
extern u32 func_020b1888(u8 *a, u32 b);
extern void func_020b02dc(u32 a, u32 b, u32 c);
extern void func_020b039c(u32 a);
void func_ov003_0213368c(void)
{
    u32 r;
    *(u8 *)(data_ov003_0213f0a0 + 0x8393) = 0;
    func_ov003_0213366c(0);
    r = func_020b1888(*(u8 **)(data_ov003_0213f0a0 + 0x168) + 0x24, 4);
    func_020b02dc(r, 0, 0);
    func_020b039c(r);
    r = func_020b1888(*(u8 **)(data_ov003_0213f0a0 + 0x168) + 0x24, 5);
    func_020b02dc(r, 0, 0);
    func_020b039c(r);
    r = func_020b1888(*(u8 **)(data_ov003_0213f0a0 + 0x168) + 0x24, 6);
    func_020b02dc(r, 0, 0);
    func_020b039c(r);
}
