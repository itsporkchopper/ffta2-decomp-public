#include "types.h"
extern u8 *func_02083330(void);
u8 *func_020f4b70(u32 i)
{
    if (i >= 0x80) return 0;
    return func_02083330() + 0x310 + 0x3000 + i;
}
