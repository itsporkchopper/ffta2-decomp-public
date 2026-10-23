#include "types.h"
extern u8 *func_020e33d8();
extern void func_020e3938(u8 *o, s32 d, s32 e);
void func_020e63ec(s32 a, s32 d)
{
    u8 *o = func_020e33d8(a);
    if (o == 0) {
        return;
    }
    func_020e3938(o, d, 0);
}
