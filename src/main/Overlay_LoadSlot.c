#include "types.h"

extern u32 gLoadedOverlayId;
extern void Overlay_UnloadCurrent(void);
extern void FS_LoadOverlay(u32 a, u32 b);

void Overlay_LoadSlot(u32 n)
{
    if (n == -1 || n == gLoadedOverlayId) {
        return;
    }
    Overlay_UnloadCurrent();
    FS_LoadOverlay(0, n);
    gLoadedOverlayId = n;
}
