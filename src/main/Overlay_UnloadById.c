#include "types.h"

extern void FS_UnloadOverlay(u32 a, u32 b);

void Overlay_UnloadById(u32 n)
{
    FS_UnloadOverlay(0, n);
}
