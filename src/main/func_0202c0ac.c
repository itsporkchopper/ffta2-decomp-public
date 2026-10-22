#include "types.h"

extern void *func_0202dc34(void *p, s32 a);
extern void func_ov000_01fff110(void *p, s32 a);
extern void func_ov000_01fff638(void *p, s32 a);

void *func_0202c0ac(u8 *p, s32 a)
{
    func_0202dc34(p, a);
    func_ov000_01fff638(p + 0x27c, a);
    func_ov000_01fff638(p + 0x2b0, a);
    func_ov000_01fff638(p + 0x2e4, a);
    return p + 0x318;
}
