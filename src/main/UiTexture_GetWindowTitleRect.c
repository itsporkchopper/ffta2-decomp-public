#include "types.h"

extern s32 UiTexture_FindWindowTitle(void);
extern s32 UiTexture_GetRect(s32, s32);

s32 UiTexture_GetWindowTitleRect(u32 n)
{
    if (n <= 1) {
        return 0;
    }
    return UiTexture_GetRect(UiTexture_FindWindowTitle(), n - 2);
}
