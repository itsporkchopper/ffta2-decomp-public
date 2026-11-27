#include "types.h"
#pragma opt_propagation off
typedef struct { u32 f0, f4, f8, fc, f10, f14, f18, f1c; } E;
extern E gMsgGroups[];
extern struct { u8 pad[0x28]; u32 f28; } gTextFontPaletteBlockCount;
extern u8 gMsgGroupPakPathFmt[];
extern s32 MsgGroup_FindIndex();
extern s32 MsgGroup_GetLoadState();
extern u32 Language_GetResourceIndex(void);
extern void OS_SPrintf();
extern u32 FileEntry_OpenPacked();
extern s32 FileEntry_GetSize(void);
extern u32 Mem_AllocFromHeap();
extern void FileEntry_ReadBlocking();
extern void FileEntry_Close();
s32 MsgGroup_LoadBlocking(u32 a, s32 b)
{
    u8 buf[0x20];
    E *e;
    e = (E *)(u32)(MsgGroup_FindIndex((u16)(b * 1000)));
    if (MsgGroup_GetLoadState(b) != 0) return 0;
    e = &gMsgGroups[(s32)e];
    OS_SPrintf(buf, gMsgGroupPakPathFmt, Language_GetResourceIndex());
    e->f8 = FileEntry_OpenPacked(gTextFontPaletteBlockCount.f28, buf, b, 1);
    e->fc = FileEntry_GetSize();
    { s32 m = e->fc; s32 f; f = m < 0 ? 0 : (m = m, 1); if (m < 0) m = -m; e->f10 = Mem_AllocFromHeap(a, m, 1, f); }
    e->f0 = a;
    FileEntry_ReadBlocking(e->f8, e->f10, e->fc);
    FileEntry_Close(e->f8);
    e->f8 = 0;
    return 1;
}
