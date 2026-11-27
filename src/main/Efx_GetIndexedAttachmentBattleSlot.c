#include "types.h"
typedef struct { u8 pad0[0x10]; u8 f10[0x1df]; u8 f1ef; u8 pad[2]; u16 b : 9; u16 c : 1; } G;
extern G *gEfxCurrentInstance;
extern struct { u8 pad[0x1e8]; s32 n; } data_0212876c;
extern s32 data_02128854[];
extern s32 Util_ZeroToOne(s32 a);
s32 Efx_GetIndexedAttachmentBattleSlot(s32 i)
{
    s32 r;
    if (gEfxCurrentInstance->c == 0) {
        if (i == -1) {
            r = Util_ZeroToOne(gEfxCurrentInstance->f10[0]);
            if (r == -1) return -1;
            return r;
        }
        r = Util_ZeroToOne(gEfxCurrentInstance->f10[i]);
        if (r == -1) return -1;
        return r;
    }
    if (i == -1) i = 0;
    if (i >= data_0212876c.n) return -1;
    r = Util_ZeroToOne(data_02128854[i]);
    if (r == -1) return -1;
    return r;
}
