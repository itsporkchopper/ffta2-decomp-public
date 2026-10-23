#include "types.h"

extern s32 func_02094160(u32);
extern u32 func_020d0c50(u32);
extern s32 func_020b4e18(s32, s32);
extern s32 func_020976e0(s32, u32, u32, u32, u32);

static inline BOOL nz(s32 h) { return func_020b4e18(h, 6) == 0; }

s32 func_021137d4(u32 a, s32 b, s32 c)
{
    s32 h = 0;
    u32 p, q, r, s;
    if (a != 0) h = func_02094160(a & 0xff);
    p = (b >> 8) & 0xff;
    q = b & 0xff;
    r = (c >> 8) & 0xff;
    s = c & 0xff;
    if (p >= 0xc4) p = func_020d0c50(p);
    if (q >= 0xc4) q = func_020d0c50(q);
    if (r >= 0xc4) r = func_020d0c50(r);
    if (s >= 0xc4) s = func_020d0c50(s);
    if (nz(h)) return 0;
    return func_020976e0(h, p, q, r, s);
}
