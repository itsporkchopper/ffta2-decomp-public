#include "types.h"
extern u8 *func_020d4b58(u32 k);
u8 func_020d62ac(u32 k)
{
    u8 *p = func_020d4b58(k);
    if (p != 0) {
        return p[6];
    }
    return 0;
}
