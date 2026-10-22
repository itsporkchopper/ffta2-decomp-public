#include "types.h"

extern u8 *data_ov007_02142960;
extern void func_020b1fdc(u8 *p);

void func_ov007_0213554c(void)
{
    u8 *p = data_ov007_02142960;
    if (p == 0) {
        return;
    }
    if (((s32)(*(u32 *)(p + 0xa8) << 29)) >> 31 == 0) {
        return;
    }
    func_020b1fdc(p);
}
