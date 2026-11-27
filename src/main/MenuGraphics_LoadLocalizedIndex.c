#include "types.h"

typedef struct {
    u32 pad[3];
    void (*cb)(s32);
} Cb;

extern void *gMenuGraphicsControl;
extern const char gMenuNcRomIndexPathFmt[];
extern void Mem_Free(void *);
extern s32 Language_GetResourceCode(void);
extern void OS_SPrintf(char *, const char *, s32);
extern s32 FileEntry_Open(char *);
extern s32 FileEntry_GetSize(s32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void FileEntry_StartRead(s32, void *, s32);
extern s32 FileEntry_IsDone(s32);
extern void FileEntry_Close(s32);

void MenuGraphics_LoadLocalizedIndex(Cb *p)
{
    char buf[0x40];
    s32 a;
    s32 b;
    if (gMenuGraphicsControl != 0) {
        Mem_Free(gMenuGraphicsControl);
    }
    OS_SPrintf(buf, gMenuNcRomIndexPathFmt, Language_GetResourceCode());
    a = FileEntry_Open(buf);
    b = FileEntry_GetSize(a);
    gMenuGraphicsControl = Mem_AllocFromHeap(0, b, 6, 0);
    FileEntry_StartRead(a, gMenuGraphicsControl, b);
    goto cond;
body:
    p->cb(1);
cond:
    if (FileEntry_IsDone(a) == 0) goto body;
    FileEntry_Close(a);
}
