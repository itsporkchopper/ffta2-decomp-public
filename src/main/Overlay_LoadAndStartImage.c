#include "types.h"

extern BOOL FS_LoadOverlayInfo(void *overlayInfo, u32 flag, u32 n);
extern BOOL Overlay_ReadImageInChunks(void *o);
extern void FS_StartOverlay(void *overlayInfo);

BOOL Overlay_LoadAndStartImage(u32 a, u32 b)
{
    u8 o[0x2c];
    if (!FS_LoadOverlayInfo(o, a, b)) {
        return 0;
    }
    if (!Overlay_ReadImageInChunks(o)) {
        return 0;
    }
    FS_StartOverlay(o);
    return 1;
}
