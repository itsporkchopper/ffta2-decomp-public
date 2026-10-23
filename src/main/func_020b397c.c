#include "types.h"

u32 func_020b397c(u8 *o)
{
    if (o != 0) {
        return *(u8 *)(*(u8 **)(o + 0x7c) + 0x35);
    }
    return 0;
}
