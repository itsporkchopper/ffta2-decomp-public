#include "types.h"

extern u8 *data_ov007_02142960;
extern void func_ov007_02134408(u8 *p, u32 v);

void func_ov007_02135648(void)
{
    if (data_ov007_02142960 == 0) {
        return;
    }
    func_ov007_02134408(data_ov007_02142960, 0);
    *(u32 *)(data_ov007_02142960 + 0xa8) |= 0x100;
}
