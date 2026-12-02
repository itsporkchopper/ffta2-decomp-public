#include "types.h"

typedef struct {
    u8 pad[4];
    u8 *sharedBuffer;
} WmSystemWorkView;

extern WmSystemWorkView *WMi_GetSystemWork(void);
extern s32 WMi_CheckStateEx(s32 n, ...);
extern void DC_InvalidateRange(void *p, u32 n);

u32 WM_GetMPReceiveBufferSize(void)
{
    WmSystemWorkView *systemWork = WMi_GetSystemWork();
    u32 n;
    s32 fl;
    if (WMi_CheckStateEx(2, 7, 8) != 0) return 0;
    DC_InvalidateRange(systemWork->sharedBuffer + 0xc, 4);
    if (*(u32 *)(systemWork->sharedBuffer + 0xc) == 1) return 0;
    DC_InvalidateRange(systemWork->sharedBuffer + 0x188, 2);
    fl = (*(u16 *)(systemWork->sharedBuffer + 0x188) == 0);
    DC_InvalidateRange(systemWork->sharedBuffer + 0x3e, 2);
    n = *(u16 *)(systemWork->sharedBuffer + 0x3e);
    if (fl == 1) {
        DC_InvalidateRange(systemWork->sharedBuffer + 0xf8, 2);
        return (((n + 0xc) * *(u16 *)(systemWork->sharedBuffer + 0xf8) + 0x29) & ~0x1f) << 1;
    }
    return ((n + 0x51) & ~0x1f) << 1;
}
