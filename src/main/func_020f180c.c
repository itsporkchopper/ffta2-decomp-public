#include "types.h"
extern u8 *ItemData_GetRecord(void);
s32 func_020f180c(u32 id)
{
    u8 *p;
    if (id < 1 || id > 0x19b) return 0;
    p = ItemData_GetRecord();
    return p[6] == 1 && *(u16 *)p == 0x1a;
}
