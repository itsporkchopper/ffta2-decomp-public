#include "types.h"
extern u32 func_020e8a70(u32 a);
extern void func_ov003_02133990(u32 a);
extern void func_ov003_02133c04(u32 a, u32 b);
void func_ov003_02133e80(u8 *a, u32 b)
{
    if (func_020e8a70(b) == 0) {
        return;
    }
    func_ov003_02133990(a[8]);
    func_ov003_02133990(a[9]);
    func_ov003_02133990(a[10]);
    func_ov003_02133990(a[11]);
    func_ov003_02133c04(b, a[0]);
}
