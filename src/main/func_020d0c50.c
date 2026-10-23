#include "types.h"
extern u8 *func_020d0be4(void);
u8 func_020d0c50(u32 a)
{
    if (a > 0x257) a = 0x257;
    return (func_020d0be4() + a)[0x100];
}
