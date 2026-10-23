#include "types.h"

extern struct { u32 a; u32 pad; u32 b; } data_02130f4c;

void func_020b293c(u8 *o)
{
    u8 *p;
    if (o == 0 || (p = *(u8 **)(o + 0x44)) == 0) {
        return;
    }
    *(u32 *)(p + 0x38) = data_02130f4c.a;
    *(u32 *)(p + 0x34) = data_02130f4c.b;
}
