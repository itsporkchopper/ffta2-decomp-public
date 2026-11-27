#include "types.h"
typedef struct { u32 w[24]; } B;
extern u32 *EventScript_GetIndexedProgramData(void);
extern void MI_CpuFill8(void *, u32, u32);
extern void EventScript_RunUntilYield(void *);
void EventScript_RunIndexedProgramUntilYield(u32 i)
{
    B b;
    u32 *p = EventScript_GetIndexedProgramData();
    u32 r = (u32)p + p[i];
    MI_CpuFill8(&b, 0, 0x60);
    b.w[4] = 0;
    b.w[5] = r;
    EventScript_RunUntilYield(&b);
}
