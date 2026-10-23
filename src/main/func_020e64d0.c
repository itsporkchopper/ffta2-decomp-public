#include "types.h"
extern u8 *data_021316b4[];
extern void func_020b27c4(u8 *o, s32 a);
void func_020e64d0(s32 a)
{
    u8 *o = data_021316b4[1];
    if (o == 0) {
        return;
    }
    func_020b27c4(o, a);
}
