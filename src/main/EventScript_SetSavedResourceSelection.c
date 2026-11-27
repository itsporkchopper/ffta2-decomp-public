#include "types.h"
typedef struct { u16 a, b; } Pt;
typedef struct { u8 p[0x14]; Pt p14, p18; } Q;
extern Q *SaveData_GetEventState(void);
extern void MI_CpuFill8(void *, s32, s32);
void EventScript_SetSavedResourceSelection(Pt *a)
{
    Q *q = SaveData_GetEventState();
    if (a != 0) {
        q->p14 = a[0];
        q->p18 = a[1];
        if (q->p14.a == 0) {
            q->p14.a = 0xffff;
        }
    } else {
        MI_CpuFill8(&q->p14, 0, 8);
    }
}
