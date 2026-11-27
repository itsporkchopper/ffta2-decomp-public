#include "types.h"
extern u16 gDualScreen3D;
extern const u8 gDualScreen3DEfxAudioArchiveNameStorage[];
extern void Sound_UnloadCommonBanks(s32);
extern void DualScreen3D_LoadAudioArchive(const u8 *, s32);
void DualScreen3D_LoadEfxAudioArchive(void)
{
    u32 v;
    Sound_UnloadCommonBanks(3);
    v = gDualScreen3D;
    if (v == 0) return;
    DualScreen3D_LoadAudioArchive(gDualScreen3DEfxAudioArchiveNameStorage + (v - 0x152) * 0x19, 0);
}
