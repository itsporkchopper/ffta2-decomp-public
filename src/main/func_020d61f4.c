#include "types.h"
extern u8 *func_020d4bb0(u32 k);
void func_020d61f4(u32 k, u8 v)
{
    u8 *p = func_020d4bb0(k);
    if (p != 0) {
        p[3] = v;
    }
}
