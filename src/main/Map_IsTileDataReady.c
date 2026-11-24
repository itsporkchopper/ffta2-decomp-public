#include "types.h"
extern u16 *gMapControl;
extern s32 Map_IsInitialized(void);
BOOL Map_IsTileDataReady(void)
{
    u32 v;
    if (Map_IsInitialized() == 0) return 0;
    v = *gMapControl;
    if (v <= 0xc) return 0;
    if (v < 0x11) return 1;
    return 0;
}
