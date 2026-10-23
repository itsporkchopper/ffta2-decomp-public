#include "types.h"
extern s32 func_02048a68(u32 a);
s32 func_020758a4(u32 a, u32 b)
{
    if (a == 0x31f) {
        if (func_02048a68(b) != 0) {
            goto yes;
        }
    }
    return 0;
yes:
    return 1;
}
