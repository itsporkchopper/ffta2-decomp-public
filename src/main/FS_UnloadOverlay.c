#include "types.h"

typedef struct { u32 f[11]; } OI;

extern BOOL FS_LoadOverlayInfo(OI *, u32, u32);
extern BOOL FS_StopOverlay(OI *);

BOOL FS_UnloadOverlay(u32 a, u32 b)
{
    OI oi;
    if (FS_LoadOverlayInfo(&oi, a, b)) {
        if (FS_StopOverlay(&oi)) {
            goto ok;
        }
    }
    return 0;
ok:
    return 1;
}
