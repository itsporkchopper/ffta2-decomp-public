#include "types.h"

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u8 *f4;
    u32 f8;
    u8 fc : 1;
} S;

extern void MI_CpuCopy8(u8 *, void *, u32);
extern u8 EventMessage_MeasureMaxLineWidth(u16, u8 *, s32);

void EventMessage_ReadRecord(u8 *base, s32 unused, s32 idx, S *o)
{
    u32 off;
    u32 v;
    off = idx * 10;
    o->fc = 0;
    MI_CpuCopy8(&base[off + 2], &o->f2, 4);
    MI_CpuCopy8(&base[off + 6], &v, 4);
    o->f1 = *(base + off + 10);
    o->f4 = base + v;
    o->f8 = 0;
    o->f0 = EventMessage_MeasureMaxLineWidth(o->f2, o->f4, 0);
}
