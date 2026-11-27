#include "types.h"
#pragma opt_propagation off

typedef struct { u8 pad[0x10]; u8 *f10; u8 pad2[0x0c]; } E;
extern E gMsgGroups[];

extern s32 Text_ResolveSubstitution(s32, s32);
extern s32 Msg_GetEncodedByteLength(s32);
extern s32 EventMessage_MeasureMaxLineWidth(u32, u8 *, s32);
extern s32 MsgGroup_FindIndex(s32);
extern s32 MsgGroup_GetNumber(void);
extern s32 MsgGroup_GetLoadState(void);
extern u32 FX_ModS32(s32, s32);
extern void MI_CpuCopy8(u8 *, void *, u32);

s32 Msg_MeasureMaxLineWidth(s32 id, s32 arg)
{
    s32 h;
    E *e;
    u16 idx;
    u8 *t;
    u32 a;
    u32 off;
    u32 v;
    if (id == 1) {
        h = Text_ResolveSubstitution(0, 0);
        a = Msg_GetEncodedByteLength(id) + 1;
        return EventMessage_MeasureMaxLineWidth(a, (u8 *)h, 0);
    }
    if (id == 0x32e8) {
        h = Text_ResolveSubstitution(1, 0);
        a = Msg_GetEncodedByteLength(id) + 1;
        return EventMessage_MeasureMaxLineWidth(a, (u8 *)h, 0);
    }
    e = (E *)MsgGroup_FindIndex(id);
    MsgGroup_GetNumber();
    if (MsgGroup_GetLoadState() != 2) {
        return 0;
    }
    e = &gMsgGroups[(s32)e];
    idx = FX_ModS32(id, 1000);
    t = e->f10;
    if (*(u16 *)t <= idx) {
        return 0;
    }
    off = idx * 10;
    MI_CpuCopy8(t + (off + 2), &a, 4);
    MI_CpuCopy8(t + (off + 6), &v, 4);
    return EventMessage_MeasureMaxLineWidth(a, t + v, arg);
}
