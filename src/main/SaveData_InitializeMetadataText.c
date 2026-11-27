#include "types.h"
#pragma opt_propagation off

typedef struct { u8 pad[0x10]; u8 *f10; u8 pad2[0x0c]; } E;
extern E gMsgGroups[];

extern u8 *SaveData_GetMetadata(void);
extern s32 MsgGroup_FindIndex(s32);
extern s32 MsgGroup_GetNumber(void);
extern s32 MsgGroup_GetLoadState(s32);
extern void MsgGroup_LoadBlocking(s32, s32);
extern void MsgGroup_Unload(s32);
extern u32 FX_ModS32(s32, s32);
extern void MI_CpuCopy8(u8 *, void *, u32);
extern void Text_Copy(u8 *, u8 *);

void SaveData_InitializeMetadataText(void)
{
    u8 *a;
    E *e;
    s32 m;
    u16 idx;
    u32 w;
    u32 v;
    a = SaveData_GetMetadata();
    e = (E *)MsgGroup_FindIndex(0x32e8);
    m = MsgGroup_GetNumber();
    idx = FX_ModS32(0x32e8, 1000);
    e = &gMsgGroups[(s32)e];
    if (MsgGroup_GetLoadState(m) != 2) {
        MsgGroup_LoadBlocking(8, 13);
        MI_CpuCopy8(e->f10 + (idx * 10 + 6), &w, 4);
        Text_Copy(a + 0x18, e->f10 + w);
        MsgGroup_Unload(13);
        return;
    }
    MI_CpuCopy8(e->f10 + (idx * 10 + 6), &v, 4);
    Text_Copy(a + 0x18, e->f10 + v);
}
