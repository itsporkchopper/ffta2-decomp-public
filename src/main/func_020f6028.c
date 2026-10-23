#include "types.h"
extern u8 *func_020cb344(u32);
BOOL func_020f6028(u32 x)
{
    if (x >= 0x80) {
        return 0;
    }
    return func_020cb344(x)[4] == 4;
}
