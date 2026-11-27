#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
typedef struct { u8 a; u8 b; u16 c; } A;
extern A data_0212ef62[];
void EventScript_InitializeTaskIndexRecords(void)
{
    s32 i = 0;
    u8 ff = 0xff;
    goto cond;
body:
    data_0212ef62[i].a = ff;
    data_0212ef62[i].b = 0;
    data_0212ef62[i].c = 0;
    i++;
cond:
    if (i < 20) goto body;
}
