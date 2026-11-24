#include "types.h"

extern struct { u8 p0; u8 f1; u8 p2[2]; s32 h; s32 w; } data_0211e0ec;
extern u8 data_0211e0f0[];
extern s32 Scene_GetCurrentId(void);
extern void func_020a18a4(s32 a, void *b);
extern void func_020a19d0(s32 a, s32 b);

void func_020e1940(void)
{
    if (data_0211e0ec.h == -1) {
        return;
    }
    if (Scene_GetCurrentId() == 3) {
        func_020a18a4(8, data_0211e0f0);
    } else {
        func_020a18a4(1, data_0211e0f0);
    }
    data_0211e0ec.h = -1;
    func_020a19d0(-1, 0);
}
