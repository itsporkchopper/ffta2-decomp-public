#include "types.h"

typedef struct { u8 pad[0x10]; u8 *f10; u8 pad2[0x0c]; } E;
extern E gMsgGroups[];

extern u8 *func_02083348(void);
extern s32 MsgGroup_FindIndex(s32);
extern u32 FX_ModS32(s32, s32);
extern void MI_CpuCopy8(u8 *, void *, u32);
extern void func_0204abc8(u8 *, u8 *);

void func_02085620(void)
{
    u8 *a;
    E *e;
    s32 n;
    u16 idx;
    u32 v;
    a = func_02083348();
    n = MsgGroup_FindIndex(1);
    idx = FX_ModS32(1, 1000);
    e = &gMsgGroups[n];
    MI_CpuCopy8(e->f10 + (idx * 10 + 6), &v, 4);
    func_0204abc8(a + 0x2c, e->f10 + v);
}
