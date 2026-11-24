#include "types.h"
extern u8 *gMapControl;
extern s32 Map_IsInitialized(void);
extern s32 func_0208ac30(void *);
BOOL func_0208f8b8(void)
{
    if (Map_IsInitialized() == 0) return 1;
    return func_0208ac30(gMapControl + 0x1c8) == 0;
}
