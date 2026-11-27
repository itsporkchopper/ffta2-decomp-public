#include "types.h"
#pragma opt_propagation off

typedef struct { u8 pad[0x10]; u8 *f10; u8 pad2[0x0c]; } E;
extern E gMsgGroups[];

extern s32 Text_ResolveSubstitution(s32, s32);
extern s32 Text_GetLineLength(void);
extern s32 MsgGroup_GetNumber(void);
extern s32 MsgGroup_GetLoadState(void);
extern s32 MsgGroup_FindIndex(s32);
extern u32 FX_ModS32(s32, s32);
extern void MI_CpuCopy8(u8 *, void *, u32);

s32 Msg_GetEncodedByteLength(s32 id)
{
    E *e;
    u16 idx;
    u8 *t;
    u32 v;
    s32 n;
    if (id == 1) {
        Text_ResolveSubstitution(0, 0);
        return Text_GetLineLength();
    }
    if (id == 0x32e8) {
        Text_ResolveSubstitution(1, 0);
        return Text_GetLineLength();
    }
    n = MsgGroup_FindIndex(id);
    MsgGroup_GetNumber();
    if (MsgGroup_GetLoadState() != 2) {
        return 0;
    }
    e = &gMsgGroups[n];
    idx = FX_ModS32(id, 1000);
    t = e->f10;
    if (*(u16 *)t <= idx) {
        return 0;
    }
    MI_CpuCopy8(t + (idx * 10 + 2), &v, 4);
    return v - 1;
}
