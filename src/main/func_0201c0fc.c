#include "types.h"
extern u32 *func_0201c1a4(u32 a);
extern u32 func_0201c454(u32 a);
extern u32 func_0201d538(u32 a, u32 b);
u32 func_0201c0fc(u32 a, u32 b)
{
    u32 *p = func_0201c1a4(a);
    u32 r;
    if (p == 0) return 0;
    r = func_0201c454(*p);
    if (r == 0) return 0;
    r = func_0201d538(r, b);
    if (r == 0) return 0;
    return r + 4;
}
