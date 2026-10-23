#include "types.h"
extern u8 *func_020e33d8(s32 a);
extern void func_020e39fc(u8 *o, s32 a, s32 b, u32 c);
void func_020e64f4(s32 a, s32 b, s32 c, u32 d)
{
    u8 *o = func_020e33d8(a);
    if (o == 0) {
        return;
    }
    func_020e39fc(o, b, c, d);
}
