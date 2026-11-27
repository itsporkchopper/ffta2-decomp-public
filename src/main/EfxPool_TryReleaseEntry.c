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
} N;

extern struct {
    u8 pad[0x290];
    u8 b290;
} gEfxPoolEntryAndLoadStatePrefix;
extern s32 Efx_PollLoadRequest(u32);
extern void Efx_CancelLoadRequest(u32);
extern void Efx_ReleaseResourceGroup(u32);

u32 EfxPool_TryReleaseEntry(N *n)
{
    switch (n->b16) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        if (Efx_PollLoadRequest(n->wc) != 0) {
            Efx_CancelLoadRequest(n->wc);
            gEfxPoolEntryAndLoadStatePrefix.b290 = 0;
            return 1;
        }
        n->b16 = 4;
        return 0;
    case 3:
        Efx_CancelLoadRequest(n->wc);
        gEfxPoolEntryAndLoadStatePrefix.b290 = 0;
        return 1;
    case 4:
        return 0;
    case 5:
    case 8:
        gEfxPoolEntryAndLoadStatePrefix.b290 = 0;
        Efx_ReleaseResourceGroup(n->w4);
        return 1;
    case 6:
        Efx_ReleaseResourceGroup(n->w4);
        n->w8 = 0;
        n->b16 = 0;
        return 1;
    case 7:
        return 0;
    default:
        return 0;
    }
}
