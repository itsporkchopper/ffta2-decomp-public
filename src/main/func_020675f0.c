#include "types.h"
extern u8 *func_020672ec(void);
extern s32 func_020620c4(u32);
extern void func_02061488(void *, u32);
extern void func_020ad5d4(u32);
void func_020675f0(s32 a)
{
    if (func_020620c4(*(u32 *)(func_020672ec() + 0xc918)) == 0) {
        *(u32 *)(func_020672ec() + 0xc918) = 0;
        return;
    }
    func_02061488(func_020672ec() + 0x9db8, 0);
    if (a == 0) return;
    func_020ad5d4(0);
}
