#include "types.h"
typedef struct { u32 p0[3]; u32 stateFlags; u8 p1[0x20]; s32 viewScaleFx12; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
BOOL Map_SetViewScale(s32 viewScale)
{
    if (Map_IsInitialized() == 0) return 0;
    if (gMapControl->viewScaleFx12 != viewScale) {
        if (gMapControl->viewScaleFx12 < 0x1000) {
            if (viewScale >= 0x1000) gMapControl->stateFlags |= 0x80;
        }
        gMapControl->viewScaleFx12 = viewScale;
    }
    return 1;
}
