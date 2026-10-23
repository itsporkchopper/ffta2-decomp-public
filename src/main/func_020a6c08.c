#include "types.h"
extern s32 func_020adb74(void);
extern void func_020e6bf0(s32 a, void *b, s32 c);
void func_020a6c08(u8 *o, s32 a)
{
    s32 m = 1;
    s32 r = func_020adb74();
    if (a == 0) {
        o[0x14] = 0;
        return;
    }
    if (a == r) m = 0;
    func_020e6bf0(a, o, m);
}
