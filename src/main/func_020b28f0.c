#include "types.h"
extern char abs_fffffa24[];
u32 func_020b28f0(u8 *o)
{
    if (o != 0) {
        return *(u32 *)(o + 0x74) + (u32)abs_fffffa24;
    }
    return 0;
}
