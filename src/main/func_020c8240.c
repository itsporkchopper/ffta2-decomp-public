#include "types.h"
typedef struct { u8 pad[0x20]; u32 f20; } R;
extern u32 *func_020ca0dc(u32 a);
extern R *func_020ca0f8(u32 *l, s32 a, s32 b);
extern s32 func_020c7f58(u32 self, s32 a, s32 b, s32 c, s32 d, u8 *e, u8 *f, u8 *g, u8 *h);
s32 func_020c8240(u32 self, s32 a, s32 b, s32 c, s32 d, u8 *e, u8 *f, u8 *g, u8 *h)
{
    s32 n = func_020c7f58(self, a, b, c, d, e, f, g, h);
    R *r;
    if (n <= 0) {
        r = func_020ca0f8(func_020ca0dc(self), a, b);
        if (r != 0) r->f20 |= 0x40;
    }
    return n;
}
