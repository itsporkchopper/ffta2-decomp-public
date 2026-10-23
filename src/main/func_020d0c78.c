#include "types.h"
extern u8 *func_020d0be4(void);
void func_020d0c78(u32 a, u8 b)
{
    if (a > 0x257) a = 0x257;
    (func_020d0be4() + a)[0x100] = b;
}
