#include "types.h"
typedef struct { u8 f0; u8 f1; u16 f2; void *f4; u32 f8; u8 fc : 1; } S;
extern void *Text_GetNextSegment(void *);
extern void *Mem_AllocSigned();
extern void MI_CpuCopy8(void *, void *, u32);
extern u8 EventMessage_MeasureMaxLineWidth(u16, void *, s32);
void EventMessage_InitOwnedTextRecord(void *a, u16 b, u32 c, S *s)
{
    void *r;
    s->f2 = b;
    s->f1 = 1;
    r = Text_GetNextSegment(a);
    goto cond;
body:
    s->f1++;
    r = Text_GetNextSegment(r);
cond:
    if (r != 0) goto body;
    s->fc = 1;
    s->f4 = Mem_AllocSigned(5, s->f2);
    MI_CpuCopy8(a, s->f4, s->f2);
    s->f8 = 0;
    s->f0 = EventMessage_MeasureMaxLineWidth(s->f2, s->f4, 0);
}
