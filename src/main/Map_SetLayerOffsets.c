#include "types.h"
typedef struct { u32 p0[3]; u32 f0c; u8 p1[0x14]; s16 f24, f26; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
extern s32 Scene3D_SetEnvironmentLayerViewOffset();
s32 Map_SetLayerOffsets(s32 a, s16 b, s16 c)
{
    if (Map_IsInitialized() == 0) return 0;
    switch (a) {
    case 0:
        if (gMapControl->f24 == b && gMapControl->f26 == c) break;
        gMapControl->f24 = b;
        gMapControl->f26 = c;
        gMapControl->f0c |= 0x80;
        break;
    case 1:
    case 2:
        return Scene3D_SetEnvironmentLayerViewOffset(a, b, c);
    }
    return 1;
}
