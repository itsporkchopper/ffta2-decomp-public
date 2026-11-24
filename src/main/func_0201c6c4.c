#include "types.h"
extern u32 SND_GetCurrentCommandTag(void);
extern void SND_FlushCommand(u32 a);
extern void SND_WaitForCommandProc(u32 a);
void func_0201c6c4(void)
{
    u32 r = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(r);
}
