#include "types.h"

typedef struct {
    u8 pad0[0x91];
    u8 f91;
    u16 lo:4;
    u16 f92:2;
} O;
extern void func_ov000_01fff638(void *, s32);
extern void func_ov000_01fff9fc(void *, s32);
extern void func_ov000_01fff110(void *, s32);
extern void func_ov000_01ffee54(void *, s32);
extern void func_ov000_01fffa90(void *);

u8 *func_ov000_01fffa38(u8 *self, s32 a) {
    func_ov000_01fff638(self, a);
    func_ov000_01fff9fc(self + 0x34, a);
    func_ov000_01fff110(self + 0x78, a);
    func_ov000_01ffee54(self + 0xc8, a);
    if (((O *)self)->f92 == 0) {
        ((O *)self)->f91 = 0;
    }
    func_ov000_01fffa90(self);
    return self + 0xd8;
}
