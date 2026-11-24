#include "types.h"

extern u32 gAudioStreamFile[];
extern u8 gAudioStreamActive;

extern void SND_StopTimer(u32 a, u32 b, u32 c, u32 d);
extern void func_02009c10(u32 a, u32 b);
extern void FS_CloseFile(u32 *h);

void AudioStream_StopAndCloseFile(void)
{
    u32 b;
    SND_StopTimer(3, 0, 1, 0);
    func_02009c10(3, 0);
    b = 0;
    gAudioStreamActive = b;
    if (gAudioStreamFile[3] & 0x10) b = 1;
    if (b != 0) {
        FS_CloseFile(gAudioStreamFile);
    }
}
