#include "types.h"

u32 gLoadedOverlayId = (u32)-1;
extern void Overlay_UnloadCurrent(void);
extern void FS_LoadOverlay(u32 a, u32 b);
extern void FS_UnloadOverlay(u32 a);

void Overlay_LoadSlot(u32 overlayId)
{
    if (overlayId == -1 || overlayId == gLoadedOverlayId) {
        return;
    }
    Overlay_UnloadCurrent();
    FS_LoadOverlay(0, overlayId);
    gLoadedOverlayId = overlayId;
}

void Overlay_UnloadCurrent(void)
{
    if (gLoadedOverlayId == -1) {
        return;
    }
    FS_UnloadOverlay(0);
    gLoadedOverlayId = -1;
}
