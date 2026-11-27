#include "types.h"
extern u8 *ItemData_GetRecord();
u32 ItemData_IsCategoryOneExceptTypeTwentySix(u32 a)
{
    u8 *p;
    if (a < 1 || a > 0x19b) return 0;
    p = ItemData_GetRecord();
    if (p[6] == 1) {
        if (*(u16 *)p != 0x1a) return 1;
    }
    return 0;
}
