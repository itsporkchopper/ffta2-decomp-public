#include "types.h"
extern u8 *data_0212eea8;
extern s32 Map_IsInitialized(void);
extern s32 func_0208acf4(void *, s32, s32, s32);
s32 func_0208f87c(s32 a)
{
    if (Map_IsInitialized() == 0) return 0;
    return func_0208acf4(data_0212eea8 + 0x1c8, 6, a, 0);
}
