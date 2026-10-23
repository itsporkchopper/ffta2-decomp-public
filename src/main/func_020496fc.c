#include "types.h"
extern u32 func_02027de8(void);
BOOL func_020496fc(u32 a)
{
    u32 r;
    if (a == 0) return 1;
    r = func_02027de8();
    return r == 2 || r == 0;
}
