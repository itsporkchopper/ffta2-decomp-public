#include "types.h"

extern u8 *data_ov006_02136200;
extern void func_021025a8(void *, s32, s32);

void func_ov006_0213589c(s32 a)
{
    func_021025a8(data_ov006_02136200 + 0x508, 0, a);
}
