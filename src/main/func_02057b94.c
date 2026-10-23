#include "types.h"
extern u32 func_020a23b8(u32 v);
extern u32 func_020a25e8(u32 v);
void func_02057b94(u16 *a, u32 *p, u32 *q)
{
    *p = func_020a23b8(a[1] << 4);
    *q = func_020a25e8(a[3] << 4);
}
