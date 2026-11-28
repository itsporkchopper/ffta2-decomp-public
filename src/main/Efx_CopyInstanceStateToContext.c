#include "types.h"

typedef struct EfxInstanceContextStateWords { u32 a, b, c, d; } EfxInstanceContextStateWords;
typedef struct EfxInstanceContextPrefixView { u8 b0; u8 pad[3]; EfxInstanceContextStateWords instanceStateSnapshot; u32 rotationOffsetX, rotationOffsetY, rotationOffsetZ; } EfxInstanceContextPrefixView;
typedef struct EfxInstanceContextSourceView { u8 pad0[3]; u8 b3; u8 pad[0x1b0]; EfxInstanceContextStateWords contextStateSnapshot; u8 pad2[0x2e]; u16 lo : 11; u16 useInstanceRotationOffset : 1; } EfxInstanceContextSourceView;
extern EfxInstanceContextPrefixView data_0212876c;
extern EfxInstanceContextStateWords gEfxInstanceContextStateSnapshotStorage;
extern u8 gEfxInstanceRotationOffsetSnapshot[];
extern u8 gEfxContextInstanceStateCopy[];
extern u8 gEfxInstanceColorModulationSnapshot[];
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);

void Efx_CopyInstanceStateToContext(EfxInstanceContextSourceView *instance)
{
    if (instance == 0) return;
    data_0212876c.b0 = instance->b3;
    gEfxInstanceContextStateSnapshotStorage = instance->contextStateSnapshot;
    if (instance->useInstanceRotationOffset) {
        data_0212876c.rotationOffsetX = 0;
        data_0212876c.rotationOffsetY = 0;
        data_0212876c.rotationOffsetZ = 0;
    } else {
        MI_CpuCopy8((u8 *)instance + 0x1a4, gEfxInstanceRotationOffsetSnapshot, 0x10);
    }
    MI_CpuCopy8((u8 *)instance + 0x194, gEfxContextInstanceStateCopy, 0x10);
    MI_CpuCopy8((u8 *)instance + 0x1c4, gEfxInstanceColorModulationSnapshot, 4);
}
