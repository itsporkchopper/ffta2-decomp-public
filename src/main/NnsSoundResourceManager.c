#include "types.h"

typedef struct {
    u32 captureMask;
    u32 alarmMask;
    u32 channelMask;
} NnsSoundResourceLocks;

NnsSoundResourceLocks gNnsSoundResourceLocks;


extern void SND_UnlockChannel(u32 a, u32 b);

void NNS_SndUnlockChannel(u32 channelMask)
{
    if (channelMask == 0) {
        return;
    }
    SND_UnlockChannel(channelMask, 0);
    gNnsSoundResourceLocks.channelMask &= ~channelMask;
}



void NNS_SndUnlockCapture(u32 m)
{
    gNnsSoundResourceLocks.captureMask &= ~m;
}



void NNS_SndFreeAlarm(u32 n)
{
    gNnsSoundResourceLocks.alarmMask &= ~(1 << n);
}



void NNSi_SndInitResourceMgr(void)
{
    gNnsSoundResourceLocks.channelMask = 0;
    gNnsSoundResourceLocks.captureMask = 0;
    gNnsSoundResourceLocks.alarmMask = 0;
}
