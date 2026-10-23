#include "types.h"
extern u32 func_02027de8(void);
BOOL func_020496a4(u32 a)
{
    u32 r;
    if (a == 0) return 1;
    r = func_02027de8();
    return r == 5 || r == 0;
}
