#include "types.h"
extern u8 *func_020d4b58(u32 k);
void func_020d6294(u32 k, u8 v)
{
    u8 *p = func_020d4b58(k);
    if (p != 0) {
        p[6] = v;
    }
}
