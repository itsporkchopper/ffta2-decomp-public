#include "types.h"

typedef struct { u8 bytes[0x14]; } FsOverlayDigest;

typedef struct FsOverlayInfo {
    u32 overlayId;
    u8 *ramAddress;
    u32 imageSize;
    u32 fc;
    void (**staticInitStart)(void);
    void (**staticInitEnd)(void);
    u8 pad18[4];
    u32 low : 24;
    u32 overlayFlags : 8;
} FsOverlayInfo;

extern FsOverlayDigest gFsEmptyOverlayDigestRangeAnchor[];
extern u32 gResourceHeap4InitializationPending;
extern u32 FSi_GetOverlayBinarySize(FsOverlayInfo *);
extern BOOL FSi_CompareDigest(u8 *, u32, u32);
extern void MI_CpuFill8(u8 *, u32, u32);
extern void OS_Terminate(void);
extern void MIi_UncompressBackward(u8 *);
extern void DC_FlushRange(u8 *, u32);

void FS_StartOverlay(FsOverlayInfo *overlayInfo)
{
    u32 binarySize = FSi_GetOverlayBinarySize(overlayInfo);
    void (**initializer)(void);
    void (**initializersEnd)(void);

    if (*(u16 *)0x027ffc40 == 2) {
        BOOL digestMatches = 0;
        if (overlayInfo->overlayFlags & 2) {
            if (overlayInfo->overlayId < (FsOverlayDigest *)(&gResourceHeap4InitializationPending + 1) - gFsEmptyOverlayDigestRangeAnchor) {
                digestMatches = FSi_CompareDigest((u8 *)&gFsEmptyOverlayDigestRangeAnchor[overlayInfo->overlayId], (u32)overlayInfo->ramAddress, binarySize);
            }
        }
        if (!digestMatches) {
            MI_CpuFill8(overlayInfo->ramAddress, 0, binarySize);
            OS_Terminate();
            return;
        }
    }
    if (overlayInfo->overlayFlags & 1) {
        MIi_UncompressBackward(overlayInfo->ramAddress + binarySize);
    }
    DC_FlushRange(overlayInfo->ramAddress, overlayInfo->imageSize);
    initializer = overlayInfo->staticInitStart;
    initializersEnd = overlayInfo->staticInitEnd;
    for (; initializer < initializersEnd; initializer++) {
        if (*initializer != 0) {
            (*initializer)();
        }
    }
}
