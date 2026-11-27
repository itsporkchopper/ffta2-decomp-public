#include "types.h"
typedef struct { void *f0; s32 f4; } G;
extern G gMenuGraphicsIconAnimationIndexStorage;
extern char gMenuGraphicsIconAnimationIndexPathStorage[];
extern s32 FileEntry_Open(char *name);
extern s32 FileEntry_GetSize(s32 h);
extern void *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void FileEntry_ReadBlocking(s32 h, void *buf, s32 n);
extern void FileEntry_Close(s32 h);
void MenuGraphics_LoadIconAnimationIndex(void)
{
    s32 h;
    s32 n;
    gMenuGraphicsIconAnimationIndexStorage.f4 = 0;
    gMenuGraphicsIconAnimationIndexStorage.f0 = 0;
    h = FileEntry_Open(gMenuGraphicsIconAnimationIndexPathStorage);
    n = FileEntry_GetSize(h);
    gMenuGraphicsIconAnimationIndexStorage.f0 = Mem_AllocFromHeap(0, n, 6, 0);
    FileEntry_ReadBlocking(h, gMenuGraphicsIconAnimationIndexStorage.f0, n);
    FileEntry_Close(h);
}
