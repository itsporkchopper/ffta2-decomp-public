#include "types.h"
extern void DualScreen3D_UnloadAudioArchive(void);
extern void Sound_RequestCommonBanks(s32);
void func_020f8cc4(void)
{
    DualScreen3D_UnloadAudioArchive();
    Sound_RequestCommonBanks(3);
}
