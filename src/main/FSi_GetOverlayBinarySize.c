#include "types.h"

typedef struct FsOverlayInfo {
    u8 pad0[8];
    u32 imageSize;
    u8 padc[0x10];
    u32 compressedSize : 24;
    u32 overlayFlags : 8;
} FsOverlayInfo;

u32 FSi_GetOverlayBinarySize(FsOverlayInfo *overlayInfo)
{
    if (overlayInfo->overlayFlags & 1) {
        return overlayInfo->compressedSize;
    }
    return overlayInfo->imageSize;
}
