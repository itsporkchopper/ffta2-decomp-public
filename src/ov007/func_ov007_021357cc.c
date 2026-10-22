#include "types.h"

extern u8 *data_ov007_02142960;
extern void func_ov007_021342a4(u8 *s, s32 a, u32 b, u32 c, u32 d);

void func_ov007_021357cc(u32 a, u32 b)
{
    if (data_ov007_02142960 == 0) {
        return;
    }
    func_ov007_021342a4(data_ov007_02142960, -1, a, b, 0);
}
