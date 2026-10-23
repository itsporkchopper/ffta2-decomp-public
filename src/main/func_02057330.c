#include "types.h"
extern u8 *func_02053150(void);
u16 func_02057330(void)
{
    u8 *o = func_02053150();
    return *(u16 *)(o + 0x372);
}
