#include "types.h"

extern void func_ov000_01fff110(void *p, s32 a);
extern void func_ov000_01ffee54(void *p, s32 a);

void *func_0202ba84(u8 *p, s32 a)
{
    func_ov000_01fff110(p, a);
    func_ov000_01fff110(p + 0x10, a);
    func_ov000_01fff110(p + 0x20, a);
    func_ov000_01ffee54(p + 0x30, a);
    return p + 0x50;
}
