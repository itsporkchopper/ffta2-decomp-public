#include "types.h"

extern void func_0202dc34(u8 *o);
extern void func_ov000_01fff638(u8 *p, s32 t);
extern void func_ov000_01fff110(u8 *p, s32 t);
extern void func_ov000_01ffee54(u8 *p, s32 t);

u8 *func_020300bc(u8 *o, s32 t)
{
    func_0202dc34(o);
    func_ov000_01fff110(o + 0x27c, t);
    func_ov000_01ffee54(o + 0x28c, t);
    func_ov000_01fff638(o + 0x29c, t);
    func_ov000_01fff638(o + 0x2d0, t);
    return o + 0x304;
}
