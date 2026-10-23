#include "types.h"
extern u8 func_02052f2c(u8 *o, s32 i);
extern void func_02052f20(u8 *o, s32 i, u8 v);
void func_02056640(u8 *o, u32 i, s32 on)
{
    u8 v;
    if (o[0x68c] <= i) {
        i = (o[0x68c] - 1) & 0xff;
    }
    v = func_02052f2c(o, i);
    if (on) v |= 1; else v &= ~1;
    func_02052f20(o, i, v);
}
