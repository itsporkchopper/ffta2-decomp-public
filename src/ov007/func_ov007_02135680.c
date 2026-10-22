#include "types.h"

extern u8 *data_ov007_02142960;
extern void func_ov007_02134580(u8 *p, u32 v);

void func_ov007_02135680(void)
{
    u8 *p = data_ov007_02142960;
    if (p == 0) {
        return;
    }
    if (p[0x7c] != 3) {
        return;
    }
    func_ov007_02134580(p, 0xb);
}
