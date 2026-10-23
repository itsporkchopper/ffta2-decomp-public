#include "types.h"
extern s32 func_02091b50(void);
extern void func_02098edc(u32);
extern void func_02091b60(u32);
extern void func_020a2a08(u32);
s32 func_0209d0a0(u32 *o, void *p)
{
    s32 r = func_02091b50();
    func_02098edc(0);
    func_02091b60(0xff);
    if (r != 0x11) return 0x10;
    func_020a2a08(3);
    o[2] = 3;
    return 0x28;
}
