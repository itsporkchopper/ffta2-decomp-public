#include "types.h"
typedef struct { u32 p0[3]; u32 f0c; u8 p1[0x20]; s32 f30; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
s32 Map_GetViewScale(void)
{
    if (Map_IsInitialized() != 0) {
        return gMapControl->f30;
    }
    return 0;
}
