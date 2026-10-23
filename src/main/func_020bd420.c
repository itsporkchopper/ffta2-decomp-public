#include "types.h"
extern u8 *func_020bd270(void);
s32 func_020bd420(u32 v)
{
    u8 *b = func_020bd270();
    if (v >= 0x80) {
        b = 0;
    } else {
        b[0x25e8] = v;
        b = (u8 *)1;
    }
    return (s32)b;
}
