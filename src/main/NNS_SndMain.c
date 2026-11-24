#include "types.h"

extern u32 SND_RecvCommandReply(u32 a);
extern void NNSi_SndPlayerMain(void);
extern void NNSi_SndCaptureMain(void);
extern void func_0201d240(void);
extern void SND_FlushCommand(u32 a);

void NNS_SndMain(void)
{
    while (SND_RecvCommandReply(0) != 0) {
    }
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    func_0201d240();
    SND_FlushCommand(0);
}
