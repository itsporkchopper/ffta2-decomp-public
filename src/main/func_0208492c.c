#include "types.h"
typedef struct { u16 v; u8 pad[30]; } E;
extern u8 gMsgGroups[];
extern u16 data_0211a238[];
extern E gMsgGroupBaseMessageIds[];
extern void func_02084898(void);
extern void MI_CpuFill8(void *, u32, u32);
extern void MsgGroup_Unload();
extern void func_02084bc0();
extern void func_020a97ac(void);
void func_0208492c(void)
{
    s32 i;
    func_02084898();
    MI_CpuFill8(gMsgGroups, 0, 0x5e0);
    i = 0;
    goto cond;
body:
    gMsgGroupBaseMessageIds[i].v = data_0211a238[i];
    i++;
cond:
    if (i < 0x2f) goto body;
    MsgGroup_Unload(0);
    func_02084bc0(8, 0);
    MsgGroup_Unload(1);
    func_02084bc0(8, 1);
    MsgGroup_Unload(9);
    func_02084bc0(8, 9);
    func_020a97ac();
}
