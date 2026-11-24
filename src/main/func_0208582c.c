#include "types.h"

extern s32 func_02085850(void);
extern s32 UiTexture_GetRect(s32, s32);

s32 func_0208582c(u32 n)
{
    if (n <= 1) {
        return 0;
    }
    return UiTexture_GetRect(func_02085850(), n - 2);
}
