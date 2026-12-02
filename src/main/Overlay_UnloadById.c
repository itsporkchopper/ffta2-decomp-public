#include "types.h"

extern BOOL FS_UnloadOverlay(u32 isArm7, u32 overlayId);

void Overlay_UnloadById(u32 n)
{
    FS_UnloadOverlay(0, n);
}
