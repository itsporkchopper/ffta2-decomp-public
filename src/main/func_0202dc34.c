#include "types.h"

extern void func_ov000_01ffee54(void *, s32);
extern void func_ov000_01fff110(void *, s32);
extern void func_ov000_01fff638(void *, s32);
extern void func_ov000_01fff9fc(void *, s32);

void *func_0202dc34(u8 *o, s32 t)
{
    func_ov000_01ffee54(o, t);
    func_ov000_01ffee54(o + 0x10, t);
    func_ov000_01ffee54(o + 0x20, t);
    func_ov000_01fff110(o + 0x30, t);
    func_ov000_01fff110(o + 0x40, t);
    func_ov000_01fff110(o + 0x50, t);
    func_ov000_01fff110(o + 0x60, t);
    func_ov000_01fff638(o + 0x70, t);
    func_ov000_01fff638(o + 0xa4, t);
    func_ov000_01fff638(o + 0xd8, t);
    func_ov000_01fff638(o + 0x10c, t);
    func_ov000_01fff638(o + 0x140, t);
    func_ov000_01fff638(o + 0x174, t);
    func_ov000_01fff638(o + 0x1a8, t);
    func_ov000_01fff9fc(o + 0x1dc, t);
    return o + 0x27c;
}
