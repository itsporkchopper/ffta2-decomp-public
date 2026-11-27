#include "types.h"

typedef struct Q { u32 a, b, c, d; } Q;
typedef struct G { u8 b0; u8 pad[3]; Q q; u32 f14, f18, f1c; } G;
typedef struct O { u8 pad0[3]; u8 b3; u8 pad[0x1b0]; Q q1b4; u8 pad2[0x2e]; u16 lo : 11; u16 fl : 1; } O;
extern G data_0212876c;
extern Q gEfxInstanceContextStateSnapshotStorage;
extern u8 gEfxInstanceRotationOffsetSnapshot[];
extern u8 data_02128790[];
extern u8 data_021287a0[];
extern void MI_CpuCopy8(void *src, void *dst, u32 n);

void Efx_CopyInstanceStateToContext(O *o)
{
    if (o == 0) return;
    data_0212876c.b0 = o->b3;
    gEfxInstanceContextStateSnapshotStorage = o->q1b4;
    if (o->fl) {
        data_0212876c.f14 = 0;
        data_0212876c.f18 = 0;
        data_0212876c.f1c = 0;
    } else {
        MI_CpuCopy8((u8 *)o + 0x1a4, gEfxInstanceRotationOffsetSnapshot, 0x10);
    }
    MI_CpuCopy8((u8 *)o + 0x194, data_02128790, 0x10);
    MI_CpuCopy8((u8 *)o + 0x1c4, data_021287a0, 4);
}
