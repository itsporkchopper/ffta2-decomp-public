#include "types.h"
extern u32 func_020f37a8(u32, s32);
extern s32 MenuWidget_GetSavedEntryState(u32);
u32 func_020f5a20(u32 x)
{
    u32 r = func_020f37a8(x, 1);
    if (r == 0xffff) {
        return 0xffff;
    }
    if (MenuWidget_GetSavedEntryState(r) != 3) {
        return 0xffff;
    }
    if (r != func_020f37a8(x, 0)) {
        r = 0xffff;
    }
    return r;
}
