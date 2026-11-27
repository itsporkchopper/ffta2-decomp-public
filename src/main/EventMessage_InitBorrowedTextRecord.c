#include "types.h"

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u8 *f4;
    u32 f8;
    u8 fc : 1;
} S;

extern s32 MsgGroup_GetLoadState(s32);
extern void MsgGroup_FindIndex(u16);
extern u8 EventMessage_MeasureMaxLineWidth(u16, u8 *, s32);

void EventMessage_InitBorrowedTextRecord(u8 *str, s32 a, S *o)
{
    o->fc = 0;
    if (MsgGroup_GetLoadState(a) != 2) {
        return;
    }
    MsgGroup_FindIndex(a * 1000);
    o->f2 = 0;
    goto cond;
body:
    ((volatile S *)o)->f2 = ((volatile S *)o)->f2 + 1;
cond:
    if (str[o->f2] != 0) goto body;
    o->f2 = o->f2 * 2;
    o->f1 = 3;
    o->f4 = str;
    o->f8 = 0;
    o->f0 = EventMessage_MeasureMaxLineWidth(o->f2, o->f4, o->f8);
}
