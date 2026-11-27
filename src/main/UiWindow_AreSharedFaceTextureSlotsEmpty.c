#include "types.h"

extern s32 UiWindow_CountSharedFaceTextureSlotsByMode(s32 n);

s32 UiWindow_AreSharedFaceTextureSlotsEmpty(void)
{
    if (UiWindow_CountSharedFaceTextureSlotsByMode(1) != 0) return 0;
    return UiWindow_CountSharedFaceTextureSlotsByMode(2) == 0;
}
