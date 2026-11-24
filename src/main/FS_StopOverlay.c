#include "types.h"

extern void FS_EndOverlay(u32);

BOOL FS_StopOverlay(u32 a)
{
    FS_EndOverlay(a);
    return 1;
}
