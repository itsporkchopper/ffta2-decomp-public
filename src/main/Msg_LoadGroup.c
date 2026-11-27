#include "types.h"
#pragma opt_propagation off
typedef struct { u32 f0, f4, f8, fc, f10, f14, f18, f1c; } E;
extern E gMsgGroups[];
extern struct { u8 pad[0x28]; u32 f28; } gTextFontPaletteBlockCount;
extern u8 gMsgPakPathFmt[];
extern s32 MsgGroup_FindIndex();
extern s32 MsgGroup_GetLoadState();
extern u32 Language_GetResourceIndex(void);
extern void OS_SPrintf();
extern u32 FileEntry_OpenPacked();
extern u32 FileEntry_GetSize(void);
extern u32 Mem_AllocFromHeap();
extern void FileEntry_StartRead();
s32 Msg_LoadGroup(u32 a, s32 b, u32 c)
{
    u8 buf[0x20];
    s32 i;
    E *e;
    i = MsgGroup_FindIndex((u16)(b * 1000));
    if (MsgGroup_GetLoadState(b) != 0) return 0;
    e = &gMsgGroups[i];
    OS_SPrintf(buf, gMsgPakPathFmt, Language_GetResourceIndex());
    e->f8 = FileEntry_OpenPacked(gTextFontPaletteBlockCount.f28, buf, b, 1);
    e->fc = FileEntry_GetSize();
    e->f10 = Mem_AllocFromHeap(a, e->fc, 1, c);
    e->f0 = a;
    FileEntry_StartRead(e->f8, e->f10, e->fc);
    return 1;
}
