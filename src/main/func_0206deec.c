#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);
extern void func_0206df28(u32, u32);
extern u32 func_02065fcc(u8 *);
void func_0206deec(u32 a, s16 *b)
{
    func_0206df28(a, (u32)b);
    if (func_02065fcc(func_0205d828(func_020672ec() + 0x9db8, a)) != 0) {
        b[1] = b[1] - 8;
    }
}
