#include "types.h"
extern u32 func_02066934(u32 a);
extern u32 func_02066964(u32 a, u32 b);
extern void ScriptVm_Destroy(u32 a);
extern void Mem_Free(void);
u32 func_02066990(u32 a, u32 b)
{
    u32 h = func_02066934(b);
    u32 r = func_02066964(h, a);
    ScriptVm_Destroy(h);
    Mem_Free();
    return r;
}
