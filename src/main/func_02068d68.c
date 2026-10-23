#include "types.h"
extern u8 *func_020672ec(void);
extern void func_01ff9218(void *, const void *, ...);
extern u32 func_0205d828(u8 *, u32);
extern void func_020642a0(u8 *, u32, u32);
extern s32 func_020643cc(u8 *, u32);
extern const u8 data_0211c504[];
s32 func_02068d68(void *self)
{
    u32 v;
    u32 h;
    func_01ff9218(self, data_0211c504, &v);
    h = func_0205d828(func_020672ec() + 0x9db8, v);
    if (h != 0) {
        func_020642a0(func_020672ec() + 0x9db8, h, 0);
        h = 1;
        goto cond;
    body:
        (*(void (**)(u32))(*(u8 **)(func_020672ec() + 0xc90c) + 0xc))(h);
    cond:
        if (func_020643cc(func_020672ec() + 0x9db8, v) == 0) goto body;
    }
    return 2;
}
