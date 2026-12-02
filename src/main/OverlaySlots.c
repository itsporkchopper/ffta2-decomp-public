#include "types.h"

u32 gLoadedOverlayId = (u32)-1;
extern void Overlay_UnloadCurrent(void);
extern BOOL FS_LoadOverlay(u32 isArm7, u32 overlayId);
extern BOOL FS_UnloadOverlay(u32 isArm7, u32 overlayId);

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
    u32 overlayId = gLoadedOverlayId;
    if (overlayId == -1) {
        return;
    }
    FS_UnloadOverlay(0, overlayId);
    gLoadedOverlayId = -1;
}
