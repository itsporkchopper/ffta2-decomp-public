#include "types.h"
extern const char *gAuctionResourceFileNames[];
extern const char gAuctionLocalizedResourcePathFmt[];
extern const char gAuctionSharedResourcePathFmt[];
extern s32 func_0201d65c(void);
extern void OS_SPrintf(char *buf, const char *fmt, ...);
extern s32 FileEntry_Open(char *buf);
extern s32 FileEntry_GetSize(void);
extern s32 Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void FileEntry_StartRead(s32 a, s32 b, s32 c);

s32 Auction_StartResourceRead(s32 id, s32 *out, s32 *sz)
{
    char buf[0x40];
    s32 n, h, neg, a;

    if ((u32)(id - 6) <= 1) {
        OS_SPrintf(buf, gAuctionLocalizedResourcePathFmt, func_0201d65c(), gAuctionResourceFileNames[id]);
    } else {
        OS_SPrintf(buf, gAuctionSharedResourcePathFmt, gAuctionResourceFileNames[id]);
    }
    *out = FileEntry_Open(buf);
    n = FileEntry_GetSize();
    a = n; neg = n < 0 ? 0 : (a = n, 1); if (a < 0) a = -a;
    h = Mem_AllocFromHeap(6, a, 3, neg);
    if (n != 0) *sz = n;
    FileEntry_StartRead(*out, h, n);
    return h;
}
