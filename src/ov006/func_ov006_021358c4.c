#include "types.h"

extern u8 *data_ov006_02136200;
extern void func_021025a8(void *, s32, s32);

void func_ov006_021358c4(s32 a)
{
    func_021025a8(data_ov006_02136200 + 0x490, 0, a);
    func_021025a8(data_ov006_02136200 + 0x4b8, 2, a);
    func_021025a8(data_ov006_02136200 + 0x4e0, 2, a);
    func_021025a8(data_ov006_02136200 + 0x508, 0, a);
}
