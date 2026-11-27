#include "types.h"
typedef struct { u8 p[0xa]; u16 h; } G;
typedef struct { u32 b : 1; } F;
extern G *data_02131168;
extern F data_02131170;
extern void Battle_RunUnitAiScriptWorker();
extern void func_020c2fec();
extern s32 func_0201e3a8(u32 w);
extern s32 func_0201e36c(s32 a);
extern u32 CallbackQueue_Enqueue(void *a, s32 b, s32 c, void *d);
void Battle_QueueUnitAiScriptWorker(void)
{
    volatile u32 t;
    u32 rr;
    u32 bb;
    if (data_02131168 == 0) return;
    if (data_02131168->h & 2) return;
    if (data_02131168->h & 1) return;
    if (data_02131170.b) {
        if (func_0201e3a8(*(u32 *)&data_02131170) != 0) return;
    }
    if (func_0201e36c(0) >= 0x20) return;
    rr = CallbackQueue_Enqueue(Battle_RunUnitAiScriptWorker, 0, 0, func_020c2fec);
    t = rr;
    *(u32 *)&data_02131170 = rr;
}
