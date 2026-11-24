#include "types.h"
extern u8 *gWorldMap;
extern void func_ov003_02136d40();
extern void func_ov003_02136da8();
extern void Task_Kill();
void func_ov003_0213eb88(u32 a)
{
    func_ov003_02136d40(a, 0x1e);
    func_ov003_02136da8(a, gWorldMap[0x8375] ? 0x26 : 0x24);
    Task_Kill(a);
    *(u32 *)(gWorldMap + 0x1b8) = 0;
}
