#include "types.h"
typedef struct { u8 pad0[8]; u8 f8; u8 pad[0x1e9]; u16 b : 9; u16 c : 1; } G;
extern G *gEfxCurrentInstance;
extern s32 gEfxContextInstanceByte3Copy[];
extern s32 Util_ZeroToOne(s32 a);
s32 Efx_GetAttachmentBattleSlot(void)
{
    s32 r;
    if (gEfxCurrentInstance->c == 0) {
        r = Util_ZeroToOne(gEfxCurrentInstance->f8);
        if (r == -1) return -1;
        return r;
    }
    r = Util_ZeroToOne(gEfxContextInstanceByte3Copy[0xe4 / 4]);
    if (r == -1) return -1;
    return r;
}
