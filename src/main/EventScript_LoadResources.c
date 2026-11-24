#include "types.h"
typedef struct { s32 f[8]; } G;
typedef struct { s32 f[5]; } H;
extern H gEventArchiveIndices;
extern G gEventResources;
extern u8 gEventAllPakPath[], gBtScrAllPakPath[];
extern void EventScript_ReleaseResources(void);
extern s32 FileEntry_OpenPacked();
extern s32 FileEntry_GetSize();
extern s32 Mem_AllocFromHeap();
extern void FileEntry_ReadBlocking();
extern void FileEntry_Close();
extern void EventScript_PrepareLoadedResources();
s32 EventScript_LoadResources(s32 a, s32 b)
{
    s32 n;
    s32 h;
    s32 p;
    EventScript_ReleaseResources();
    h = FileEntry_OpenPacked(gEventArchiveIndices.f[0], gEventAllPakPath, a, 1);
    n = FileEntry_GetSize();
    if (n == 4) {
        FileEntry_Close(h);
        return 0;
    }
    p = Mem_AllocFromHeap(2, n >= 0 ? n : -n, 2, 0);
    FileEntry_ReadBlocking(h, p, n);
    FileEntry_Close(h);
    gEventResources.f[0] = p;
    if (b != 0) {
        h = FileEntry_OpenPacked(gEventArchiveIndices.f[2], gBtScrAllPakPath, b, 1);
        n = FileEntry_GetSize();
        if (n <= 0) {
            FileEntry_Close(h);
            goto end;
        }
        p = Mem_AllocFromHeap(2, n >= 0 ? n : -n, 2, 0);
        FileEntry_ReadBlocking(h, p, n);
        FileEntry_Close(h);
        gEventResources.f[2] = p;
    }
end:
    EventScript_PrepareLoadedResources(a);
    return 1;
}
