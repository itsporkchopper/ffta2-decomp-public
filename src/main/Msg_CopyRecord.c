#include "types.h"
#pragma opt_propagation off
typedef struct { u8 f0; u8 f1; u16 f2; void *f4; u32 f8; u8 fc : 1; } S;
typedef struct { u32 f0, f4, f8, fc; u8 *f10; u32 f14, f18, f1c; } E;
extern E gMsgGroups[];
extern s32 MsgGroup_FindIndex();
extern s32 MsgGroup_GetNumber();
extern s32 MsgGroup_GetLoadState();
extern u32 FX_ModS32();
extern void *Mem_AllocSigned();
extern void MI_CpuCopy8(void *, void *, u32);
extern u8 EventMessage_MeasureMaxLineWidth(u16, void *, s32);
void Msg_CopyRecord(u32 x, S *s)
{
    u32 off;
    u16 *p;
    u8 *d;
    u32 idx;
    s32 k;
    s32 v;
    E *e;
    s->fc = 1;
    k = MsgGroup_FindIndex(x);
    if (MsgGroup_GetLoadState(MsgGroup_GetNumber(k)) != 2) return;
    e = &gMsgGroups[k];
    idx = (u16)FX_ModS32(x, 1000);
    d = e->f10;
    if (*(u16 *)d <= idx) return;
    off = idx * 10;
    MI_CpuCopy8(d + (off + 2), &s->f2, 4);
    MI_CpuCopy8(d + (off + 6), &v, 4);
    s->f1 = d[(idx + 1) * 10];
    s->f4 = Mem_AllocSigned(5, s->f2);
    MI_CpuCopy8(d + v, s->f4, s->f2);
    s->f8 = 0;
    s->f0 = EventMessage_MeasureMaxLineWidth(s->f2, s->f4, 0);
}
