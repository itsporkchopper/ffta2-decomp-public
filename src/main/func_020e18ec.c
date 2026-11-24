#include "types.h"

extern struct { u8 p0; u8 f1; u8 p2[2]; s32 h; s32 w; } data_0211e0ec;
extern s32 Scene_GetCurrentId(void);
extern s32 func_020a1768(s32 a, s32 b);

void func_020e18ec(void)
{
    if (data_0211e0ec.h != -1) {
        return;
    }
    if (Scene_GetCurrentId() == 3) {
        data_0211e0ec.h = func_020a1768(8, 0x3200);
    } else {
        data_0211e0ec.h = func_020a1768(1, 0x3200);
    }
}
