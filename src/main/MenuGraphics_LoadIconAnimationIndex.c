#include "types.h"
typedef struct { void *f0; s32 f4; } G;
extern G data_021316e0;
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
    data_021316e0.f4 = 0;
    data_021316e0.f0 = 0;
    h = FileEntry_Open(gMenuGraphicsIconAnimationIndexPathStorage);
    n = FileEntry_GetSize(h);
    data_021316e0.f0 = Mem_AllocFromHeap(0, n, 6, 0);
    FileEntry_ReadBlocking(h, data_021316e0.f0, n);
    FileEntry_Close(h);
}
