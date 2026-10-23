#include "types.h"
extern u8 *func_020d4bb0(u32 k);
u8 func_020d620c(u32 k)
{
    u8 *p = func_020d4bb0(k);
    if (p != 0) {
        return p[3];
    }
    return 0;
}
