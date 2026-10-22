#include "types.h"
typedef struct X { u32 f0; u16 f4; } X;
extern X *func_0201c140(u32 a);
extern s32 func_0201c768(u32 a, u32 b, u32 c, u32 d, u32 e);
extern u32 func_0201c9d4(u32 a, u32 b, u32 c);
extern u32 func_0201c454(u32 a);
u32 func_0201c6e4(u32 a, u32 b, u32 c, u32 d, u32 *out)
{
    X *x = func_0201c140(a);
    u32 r;
    if (x == 0) return 2;
    r = func_0201c768(x->f4, b, c, d, 0);
    if (r != 0) return r;
    if (b & 1) {
        r = func_0201c9d4(x->f0, c, d);
        if (r == 0) return 6;
    } else {
        r = func_0201c454(x->f0);
    }
    if (out != 0) *out = r;
    return 0;
}
