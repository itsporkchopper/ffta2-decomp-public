#include "types.h"
extern void func_0202ba84(u8 *o, s32 t);
extern void func_ov000_01fff9fc(u8 *p, s32 t);
extern void func_ov000_01fff110(u8 *p, s32 t);
u8 *func_020d6cbc(u8 *o, s32 t)
{
    func_0202ba84(o, t);
    func_ov000_01fff9fc(o + 0x50, t);
    func_ov000_01fff110(o + 0x94, t);
    return o + 0xa8;
}
