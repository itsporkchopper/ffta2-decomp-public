#include "types.h"

extern u8 *func_020bca94(void);

u8 *func_020b5874(s32 n)
{
    s32 i = n - 1;

    if (i < 0 || i > 0x11) {
        return func_020bca94();
    }
    return func_020bca94() + (n - 1) * 0x48;
}
