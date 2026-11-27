#include "types.h"
typedef struct { u32 a, b; } E;
typedef struct { E e[5]; u8 pad[0x1c]; u16 f44 : 1; u16 f44b : 1; } Q;
typedef struct { u8 pad[8]; Q *q; } A;
extern u32 gBattleCalcProgramPaths[];
extern u32 File_ReadAllocated(u32 a, void *b, void *c, s32 d);
#pragma opt_strength_reduction off
void BattleCalc_LoadResourcesTask(A *a)
{
    Q *q = a->q;
    u32 sp;
    u32 i = 0;
    goto cond;
body:
    q->e[i].b = File_ReadAllocated(gBattleCalcProgramPaths[i], &sp, a, 1);
    i++;
cond:
    if (i < 5) goto body;
    q->f44 = 0;
    q->f44b = 1;
}
#pragma opt_strength_reduction reset
