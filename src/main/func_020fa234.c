#include "types.h"
extern u8 *func_0202ba84(u8 *, u32);
extern void func_ov000_01fff9fc(void *, u32);
extern void func_ov000_01fff638(void *, u32);
extern void func_ov000_01ffee54(void *, u32);
u8 *func_020fa234(u8 *o, u32 a)
{
    func_0202ba84(o, a);
    func_ov000_01fff9fc(o + 0x50, a);
    func_ov000_01fff638(o + 0x94, a);
    func_ov000_01fff638(o + 0xc8, a);
    func_ov000_01ffee54(o + 0xfc, a);
    func_ov000_01fff638(o + 0x10c, a);
    func_ov000_01ffee54(o + 0x140, a);
    func_ov000_01ffee54(o + 0x150, a);
    func_ov000_01fff9fc(o + 0x160, a);
    return o + 0x1a8;
}
