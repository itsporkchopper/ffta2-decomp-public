#include "types.h"
extern u8 *data_ov003_0213f0a0;
extern void func_ov003_02136d40();
extern void func_ov003_02136da8();
extern void func_0201dcb8();
void func_ov003_0213eb88(u32 a)
{
    func_ov003_02136d40(a, 0x1e);
    func_ov003_02136da8(a, data_ov003_0213f0a0[0x8375] ? 0x26 : 0x24);
    func_0201dcb8(a);
    *(u32 *)(data_ov003_0213f0a0 + 0x1b8) = 0;
}
