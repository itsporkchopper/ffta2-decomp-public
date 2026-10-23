#include "types.h"
extern u8 *data_021315e4;
extern u8 *func_020d4b58(u32 k);
u8 *func_020d4bb0(u32 k)
{
    u8 *p;
    if (data_021315e4 == 0) {
        return 0;
    }
    p = func_020d4b58(k);
    if (p != 0) {
        return p + 0xc;
    }
    return 0;
}
