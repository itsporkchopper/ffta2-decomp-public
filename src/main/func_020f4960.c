#include "types.h"
extern u8 *func_02083330(void);
u8 *func_020f4960(u32 i)
{
    if (i >= 0x80) return 0;
    return func_02083330() + 0x290 + 0x3000 + i;
}
