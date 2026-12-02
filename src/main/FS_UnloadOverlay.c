#include "types.h"

typedef struct { u32 f[11]; } FsOverlayInfo;

extern BOOL FS_LoadOverlayInfo(FsOverlayInfo *, u32, u32);
extern BOOL FS_StopOverlay(FsOverlayInfo *);

BOOL FS_UnloadOverlay(u32 isArm7, u32 overlayId)
{
    FsOverlayInfo overlayInfo;
    if (FS_LoadOverlayInfo(&overlayInfo, isArm7, overlayId)) {
        if (FS_StopOverlay(&overlayInfo)) {
            goto ok;
        }
    }
    return 0;
ok:
    return 1;
}
