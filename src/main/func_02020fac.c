#include "types.h"

extern s32 data_021277ec;
extern s8 data_021277e5;
extern s32 SND_RecvCommandReply(s32);
extern void SND_StopTimer(s32, s32, s32, s32);
extern u32 SND_GetCurrentCommandTag(void);
extern u32 SND_FlushCommand(u32);
extern void SND_WaitForCommandProc(u32);

void func_02020fac(void)
{
    u32 s;
    s32 i;

    if (data_021277ec != 0) {
        return;
    }
    i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    SND_StopTimer(3, 0, 1, 0);
    s = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(s);
    data_021277e5 = 2;
}
