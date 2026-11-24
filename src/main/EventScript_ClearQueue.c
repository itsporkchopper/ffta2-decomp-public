#include "types.h"
typedef struct { u8 p[7]; s8 n; s16 q[6]; } Q;
extern Q *SaveData_GetEventState(void);
extern void MI_CpuFill8(void *, s32, s32);
void EventScript_ClearQueue(void)
{
    Q *q = SaveData_GetEventState();
    q->n = 0;
    MI_CpuFill8(q->q, 0, 0xc);
}
