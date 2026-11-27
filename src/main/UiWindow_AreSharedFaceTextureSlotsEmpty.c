#include "types.h"

extern s32 func_020dd3b4(s32 n);

s32 UiWindow_AreSharedFaceTextureSlotsEmpty(void)
{
    if (func_020dd3b4(1) != 0) return 0;
    return func_020dd3b4(2) == 0;
}
