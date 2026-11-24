#include "types.h"

extern u8 *data_ov007_02142960;
extern void UiObj_Destroy(u8 *p);

void func_ov007_0213554c(void)
{
    u8 *p = data_ov007_02142960;
    if (p == 0) {
        return;
    }
    if (((s32)(*(u32 *)(p + 0xa8) << 29)) >> 31 == 0) {
        return;
    }
    UiObj_Destroy(p);
}
