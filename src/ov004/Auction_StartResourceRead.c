#include "types.h"
extern const char *gAuctionResourceFileNames[];
extern const char gAuctionLocalizedResourcePathFmt[];
extern const char gAuctionSharedResourcePathFmt[];
extern s32 Language_GetResourceCode(void);
extern void OS_SPrintf(char *buf, const char *fmt, ...);
extern s32 FileEntry_Open(char *buf);
extern s32 FileEntry_GetSize(void);
extern s32 Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void FileEntry_StartRead(s32 a, s32 b, s32 c);

s32 Auction_StartResourceRead(s32 id, s32 *outFileHandle, s32 *outFileSize)
{
    char pathBuffer[0x40];
    s32 fileSize, readBuffer, fromFront, allocationSize;

    if ((u32)(id - 6) <= 1) {
        OS_SPrintf(pathBuffer, gAuctionLocalizedResourcePathFmt, Language_GetResourceCode(), gAuctionResourceFileNames[id]);
    } else {
        OS_SPrintf(pathBuffer, gAuctionSharedResourcePathFmt, gAuctionResourceFileNames[id]);
    }
    *outFileHandle = FileEntry_Open(pathBuffer);
    fileSize = FileEntry_GetSize();
    allocationSize = fileSize; fromFront = fileSize < 0 ? 0 : (allocationSize = fileSize, 1); if (allocationSize < 0) allocationSize = -allocationSize;
    readBuffer = Mem_AllocFromHeap(6, allocationSize, 3, fromFront);
    if (fileSize != 0) *outFileSize = fileSize;
    FileEntry_StartRead(*outFileHandle, readBuffer, fileSize);
    return readBuffer;
}
