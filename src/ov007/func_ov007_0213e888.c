#include "types.h"

extern void func_ov007_0213e738(u8 *p);

void func_ov007_0213e888(u8 *p, s16 a, s16 b)
{
    if (p == 0) {
        return;
    }
    *(s16 *)(p + 0x88) = a;
    *(s16 *)(p + 0x8a) = b;
    func_ov007_0213e738(p);
}
