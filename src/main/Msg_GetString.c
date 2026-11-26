#include "types.h"

typedef struct { u8 pad[0x10]; u8 *f10; u8 pad2[0x0c]; } E;
extern E gMsgGroups[];

extern s32 Text_ResolveSubstitution(s32, s32);
extern void Msg_GetGroupNumber(s32);
extern s32 MsgGroup_GetLoadState(void);
extern s32 MsgGroup_FindIndex(s32);
extern u32 FX_ModS32(s32, s32);
extern void MI_CpuCopy8(u8 *, void *, u32);

s32 Msg_GetString(s32 id, s32 *out1, s32 *out2)
{
    E *e;
    u16 idx;
    u8 *t;
    u32 v;
    s32 r;
    if (id == 1) {
        if (out1 != 0) {
            *out1 = Text_ResolveSubstitution(0, 0);
        }
        if (out2 != 0) {
            *out2 = 0;
        }
        return Text_ResolveSubstitution(0, 0);
    }
    if (id == 0x32e8) {
        if (out1 != 0) {
            *out1 = Text_ResolveSubstitution(1, 0);
        }
        if (out2 != 0) {
            *out2 = 0;
        }
        return Text_ResolveSubstitution(1, 0);
    }
    Msg_GetGroupNumber(id);
    if (MsgGroup_GetLoadState() != 2) {
        return 0;
    }
    e = &gMsgGroups[MsgGroup_FindIndex(id)];
    idx = FX_ModS32(id, 1000);
    t = e->f10;
    if (*(u16 *)t <= idx) {
        return 0;
    }
    MI_CpuCopy8(t + (idx * 10 + 6), &v, 4);
    r = (s32)(e->f10 + v);
    if (out1 != 0) {
        *out1 = r;
    }
    return r;
}
