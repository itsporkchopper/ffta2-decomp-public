#include "types.h"

extern void func_ov000_01ffee54(void *, s32);

u8 *func_ov000_01fff9fc(u8 *self, s32 a) {
    func_ov000_01ffee54(self, a);
    func_ov000_01ffee54(self + 0x10, a);
    func_ov000_01ffee54(self + 0x20, a);
    func_ov000_01ffee54(self + 0x30, a);
    return self + 0x44;
}
