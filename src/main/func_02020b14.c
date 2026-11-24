#include "types.h"

extern s8 data_021277e7;
extern s32 SND_RecvCommandReply(s32);
extern void func_02020928(void);
extern u32 SND_GetCurrentCommandTag(void);
extern u32 SND_FlushCommand(u32);
extern void SND_WaitForCommandProc(u32);

void func_02020b14(void)
{
    u32 s;
    s32 i;

    if (data_021277e7 == 0) {
        return;
    }
    i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    func_02020928();
    s = SND_GetCurrentCommandTag();
    SND_FlushCommand(2);
    SND_WaitForCommandProc(s);
    SND_FlushCommand(0);
}
