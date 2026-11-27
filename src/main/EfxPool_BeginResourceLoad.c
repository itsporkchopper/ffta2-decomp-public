#include "types.h"

typedef struct N {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
    u16 h14;
    u8 b16 : 4;
    u8 b16h : 4;
    u8 b17;
    u32 w18;
    u32 w1c;
    u8 b20;
    u8 pad21[3];
    u32 w24;
} N;

extern struct {
    u8 pad[0x290];
    u8 b290;
} gEfxPoolEntryAndLoadStatePrefix;
extern u32 Efx_GetResourceFileSize(u32, u32);
extern u32 Efx_AcquireLoadRequest(void);
extern s32 Efx_StartLoadRequest(u32, u32, u32, u32);

u32 EfxPool_BeginResourceLoad(N *n)
{
    if (gEfxPoolEntryAndLoadStatePrefix.b290 != 0) {
        n->b16 = 1;
        return 1;
    }
    n->w10 = Efx_GetResourceFileSize(n->w24, n->h14);
    n->wc = Efx_AcquireLoadRequest();
    if (Efx_StartLoadRequest(n->w24, n->h14, n->w10, n->wc) == 0) {
        n->b20 = 1;
    }
    n->b16 = 2;
    gEfxPoolEntryAndLoadStatePrefix.b290 = 1;
    return 1;
}
