#include "types.h"

extern s32 gLoadedOverlayId;
extern void FS_UnloadOverlay(u32 a);

void Overlay_UnloadCurrent(void)
{
    if (gLoadedOverlayId == -1) {
        return;
    }
    FS_UnloadOverlay(0);
    gLoadedOverlayId = -1;
}
