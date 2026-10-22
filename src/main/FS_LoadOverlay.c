#include "types.h"

typedef struct { u32 f[11]; } OI;

extern BOOL FS_LoadOverlayInfo(OI *, u32, u32);
extern BOOL FS_LoadOverlayFile(OI *);
extern void FS_StartOverlay(OI *);

BOOL FS_LoadOverlay(u32 a, u32 b)
{
    OI oi;
    if (FS_LoadOverlayInfo(&oi, a, b)) {
        if (FS_LoadOverlayFile(&oi)) {
            goto ok;
        }
    }
    return 0;
ok:
    FS_StartOverlay(&oi);
    return 1;
}
