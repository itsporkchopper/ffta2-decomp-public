#include "types.h"
typedef struct { u16 v; u8 pad[30]; } E;
extern u8 gMsgGroups[];
extern u16 gMsgGroupInitialBaseMessageIds[];
extern E gMsgGroupBaseMessageIds[];
extern void Msg_LoadLocalizedArchiveIndex(void);
extern void MI_CpuFill8(void *, u32, u32);
extern void MsgGroup_Unload();
extern void MsgGroup_LoadBlocking();
extern void MenuGraphics_LoadUnitArchiveIndex(void);
void Msg_InitializeGroupsAndArchiveIndices(void)
{
    s32 i;
    Msg_LoadLocalizedArchiveIndex();
    MI_CpuFill8(gMsgGroups, 0, 0x5e0);
    i = 0;
    goto cond;
body:
    gMsgGroupBaseMessageIds[i].v = gMsgGroupInitialBaseMessageIds[i];
    i++;
cond:
    if (i < 0x2f) goto body;
    MsgGroup_Unload(0);
    MsgGroup_LoadBlocking(8, 0);
    MsgGroup_Unload(1);
    MsgGroup_LoadBlocking(8, 1);
    MsgGroup_Unload(9);
    MsgGroup_LoadBlocking(8, 9);
    MenuGraphics_LoadUnitArchiveIndex();
}
