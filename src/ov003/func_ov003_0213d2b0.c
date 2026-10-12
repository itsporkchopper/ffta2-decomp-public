#include "types.h"
extern void func_020cad14(u32 a);
extern void func_ov003_021340cc(u32 a);
u32 func_ov003_0213d2b0(u8 *p)
{
    u32 r = p[3];
    if (r == 0) {
        return 0;
    }
    func_020cad14(r);
    func_ov003_021340cc(r);
    return r;
}
