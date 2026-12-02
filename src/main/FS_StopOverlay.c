#include "types.h"

extern void FS_EndOverlay(u32);

BOOL FS_StopOverlay(u32 overlayInfo)
{
    FS_EndOverlay(overlayInfo);
    return 1;
}
