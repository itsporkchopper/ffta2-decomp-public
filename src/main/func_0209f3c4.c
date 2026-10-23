#include "types.h"
extern void func_0208a3f0(void);
extern void func_02113398(s32 a);
extern void func_021133d0(void);
extern void func_0208a3ec(void);
s32 func_0209f3c4(u8 *self, u8 *cmd) {
    func_0208a3f0();
    func_02113398(cmd[2]);
    *(void **)(self + 0x1c) = (void *)func_021133d0;
    *(void **)(self + 8) = (void *)func_0208a3ec;
    return 0x15;
}
