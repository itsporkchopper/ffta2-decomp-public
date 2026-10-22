#include "types.h"

extern void *func_0202dc34(void *p, s32 a);
extern void func_ov000_01fff110(void *p, s32 a);
extern void func_ov000_01fff638(void *p, s32 a);

void *func_0202bfec(u8 *p, s32 a)
{
    func_0202dc34(p, a);
    func_ov000_01fff110(p + 0x27c, a);
    func_ov000_01fff110(p + 0x28c, a);
    func_ov000_01fff110(p + 0x29c, a);
    func_ov000_01fff110(p + 0x2ac, a);
    func_ov000_01fff638(p + 0x2bc, a);
    func_ov000_01fff638(p + 0x2f0, a);
    return p + 0x324;
}
