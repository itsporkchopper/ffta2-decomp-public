#include "types.h"
extern void DualScreen3D_UnloadAudioArchive(void);
extern void Sound_RequestCommonBanks(s32);
void DualScreen3D_UnloadArchiveAndRequestCommonBanks(void)
{
    DualScreen3D_UnloadAudioArchive();
    Sound_RequestCommonBanks(3);
}
