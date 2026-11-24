#include "types.h"
extern u8 *gMapControl;
extern s32 Map_IsInitialized(void);
extern s32 func_0208acf4(void *, s32, s32, s32);
s32 func_0208f87c(s32 a)
{
    if (Map_IsInitialized() == 0) return 0;
    return func_0208acf4(gMapControl + 0x1c8, 6, a, 0);
}
