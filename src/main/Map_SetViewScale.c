#include "types.h"
typedef struct { u32 p0[3]; u32 f0c; u8 p1[0x20]; s32 f30; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
BOOL Map_SetViewScale(s32 a)
{
    if (Map_IsInitialized() == 0) return 0;
    if (gMapControl->f30 != a) {
        if (gMapControl->f30 < 0x1000) {
            if (a >= 0x1000) gMapControl->f0c |= 0x80;
        }
        gMapControl->f30 = a;
    }
    return 1;
}
