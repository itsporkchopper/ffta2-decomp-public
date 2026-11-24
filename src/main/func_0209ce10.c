#include "types.h"
extern s32 Unit_ResolveSelector(u32);
extern void Unit_GetTilePosition(s32, u8 *, u8 *);
extern u32 func_02090250(u32, u32);
extern void func_020921c0(s16 *, s16 *, u8 *, u32, ...);
extern s32 func_02095660(s32, s32, u32, u32);
extern void func_020956f4(void);
s32 func_0209ce10(u32 *o, u8 *p)
{
    s16 xy[2];
    u8 pad[2];
    u8 a[2];
    s32 r;
    u32 b;
    r = Unit_ResolveSelector(p[2]);
    if (r == 0) return 0x10;
    Unit_GetTilePosition(r, &a[1], &a[0]);
    b = a[0];
    func_020921c0(&xy[1], &xy[0], pad, a[1], func_02090250(a[1], b), b);
    xy[1] -= 0x80;
    xy[0] -= 0x74;
    r = func_02095660(xy[1], xy[0], p[3], p[4]);
    if (r != 0x10)
        o[7] = (u32)func_020956f4;
    return r;
}
