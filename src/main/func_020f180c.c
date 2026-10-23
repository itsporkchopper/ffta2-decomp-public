#include "types.h"
extern u8 *func_020cb3bc(void);
s32 func_020f180c(u32 id)
{
    u8 *p;
    if (id < 1 || id > 0x19b) return 0;
    p = func_020cb3bc();
    return p[6] == 1 && *(u16 *)p == 0x1a;
}
