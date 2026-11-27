#include "types.h"
typedef struct { u8 pad0[0x10]; u8 f10[0x1df]; u8 f1ef; u8 pad[2]; u16 b : 9; u16 c : 1; } G;
extern G *gEfxCurrentInstance;
extern struct { u8 pad[0x1e8]; s32 n; } data_0212876c;
extern s32 data_02128854[];
s32 Efx_GetInitialOrExternalInputValue(s32 i)
{
    if (gEfxCurrentInstance->c == 0) {
        if (i > gEfxCurrentInstance->f1ef) return -1;
        return gEfxCurrentInstance->f10[i];
    }
    if (i == -1) i = 0;
    if (i >= data_0212876c.n) return -1;
    return data_02128854[i];
}
