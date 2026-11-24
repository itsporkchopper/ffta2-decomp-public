#include "types.h"

extern s8 gAudioStreamActive;
extern s32 data_021277ac;
extern s32 data_021277a8;
extern s32 data_021277a0;
extern s32 gAudioStreamFadeTargetVolume;
extern s32 gAudioStreamVolume;
extern s32 data_021277b0;
extern s32 SND_RecvCommandReply(s32);
extern void func_02009c30(s32, s32, s32);
extern u32 SND_FlushCommand(u32);

void AudioStream_UpdateVolumeFade(void)
{
    s32 n;
    s32 i;

    if (gAudioStreamActive == 0) {
        return;
    }
    n = data_021277ac;
    if (n > 0) {
        n = n - 1;
        data_021277ac = n;
        if (n > 0) {
            s32 base = data_021277a8;
            gAudioStreamVolume = base + ((data_021277a0 - n) * (gAudioStreamFadeTargetVolume - base)) / data_021277a0;
        } else {
            gAudioStreamVolume = gAudioStreamFadeTargetVolume;
        }
    }
    if (data_021277b0 == gAudioStreamVolume) {
        return;
    }
    data_021277b0 = gAudioStreamVolume;
    i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    func_02009c30(3, gAudioStreamVolume / 10000, 0);
    SND_FlushCommand(0);
}
