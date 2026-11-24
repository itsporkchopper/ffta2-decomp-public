#include "types.h"

extern void func_0201bf2c(void);
extern void SND_StopTimer(u32 a, u32 b, u32 c, u32 d);
extern u32 SND_GetCurrentCommandTag(void);
extern void SND_FlushCommand(u32 a);
extern void SND_WaitForCommandProc(u32 a);

void func_0201b2c0(void)
{
    u32 t;
    func_0201bf2c();
    SND_StopTimer(0, 0, 0, 0);
    t = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(t);
}
