#include "types.h"
typedef struct { u8 p[0x20]; s16 f20, f22; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized(void);
s32 Map_GetViewPosition(s16 *viewXOut, s16 *viewYOut)
{
    if (Map_IsInitialized() == 0) return 0;
    *viewXOut = gMapControl->f20;
    *viewYOut = gMapControl->f22;
    return 1;
}
