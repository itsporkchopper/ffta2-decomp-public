#include "types.h"
extern u8 *func_02083330(void);
u32 *func_020f21b8(u32 i)
{
    if (i >= 0x200) return 0;
    return (u32 *)(func_02083330() + 0xa90 + 0x2000) + i;
}
