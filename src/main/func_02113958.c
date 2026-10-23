#include "types.h"
extern u8 *func_020bd270(void);
u32 func_02113958(void)
{
    return *(u32 *)(func_020bd270() + 0x25dc);
}
