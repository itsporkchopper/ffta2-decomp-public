#include "types.h"
extern u16 *data_0212eea8;
extern s32 Map_IsInitialized(void);
BOOL Map_IsTileDataReady(void)
{
    u32 v;
    if (Map_IsInitialized() == 0) return 0;
    v = *data_0212eea8;
    if (v <= 0xc) return 0;
    if (v < 0x11) return 1;
    return 0;
}
