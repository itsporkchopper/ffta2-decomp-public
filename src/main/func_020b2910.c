#include "types.h"

extern struct { u32 a; u32 pad; u32 b; } data_02130f4c;

void func_020b2910(u8 *o)
{
    u8 *p;
    if (o == 0 || (p = *(u8 **)(o + 0x44)) == 0) {
        return;
    }
    data_02130f4c.a = *(u32 *)(p + 0x38);
    data_02130f4c.b = *(u32 *)(p + 0x34);
}
