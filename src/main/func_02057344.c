#include "types.h"
extern u8 *func_02053150(void);
u32 func_02057344(void)
{
    u8 *o = func_02053150();
    return *(u32 *)(o + 0x388);
}
