#include "types.h"

extern u32 SND_RecvCommandReply(u32 a);
extern void NNSi_SndPlayerMain(void);
extern void NNSi_SndCaptureMain(void);
extern void NNSi_SndArcStrmMain(void);
extern void SND_FlushCommand(u32 a);

void NNS_SndMain(void)
{
    while (SND_RecvCommandReply(0) != 0) {
    }
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    NNSi_SndArcStrmMain();
    SND_FlushCommand(0);
}
