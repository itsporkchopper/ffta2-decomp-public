#include "types.h"

extern s32 func_0201ecf0(u8 *p);

BOOL func_ov007_02140ae0(u8 *p)
{
    if (p == 0) {
        return 0;
    }
    if (func_0201ecf0(p + 0x6d8) == 0) {
        return 1;
    }
    return func_0201ecf0(p + 0x6ee) == 0;
}
