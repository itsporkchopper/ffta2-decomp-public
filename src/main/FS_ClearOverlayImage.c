#include "types.h"

typedef struct FsOverlayInfo {
    u32 f0;
    u8 *ramAddress;
    u32 imageSize;
    u32 bssSize;
} FsOverlayInfo;

extern void IC_InvalidateRange(u8 *, u8 *);
extern void DC_InvalidateRange(u8 *, u8 *);
extern void MI_CpuFill8(u8 *, u32, u32);

void FS_ClearOverlayImage(FsOverlayInfo *overlayInfo)
{
    u8 *imageBase = overlayInfo->ramAddress;
    u32 imageSize = overlayInfo->imageSize;
    u8 *c = (u8 *)(imageSize + overlayInfo->bssSize);

    IC_InvalidateRange(imageBase, c);
    DC_InvalidateRange(imageBase, c);
    MI_CpuFill8(imageBase + imageSize, 0, (u32)c - imageSize);
}
