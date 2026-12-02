#include "types.h"

typedef struct {
    u8 pad[4];
    u8 *sharedBuffer;
} WmSystemWorkView;

extern WmSystemWorkView *WMi_GetSystemWork(void);
extern s32 WMi_CheckStateEx(s32 n, ...);
extern void DC_InvalidateRange(void *p, u32 n);

u32 WM_GetMPSendBufferSize(void)
{
    WmSystemWorkView *systemWork = WMi_GetSystemWork();
    if (WMi_CheckStateEx(2, 7, 8) != 0) return 0;
    DC_InvalidateRange(systemWork->sharedBuffer + 0xc, 4);
    if (*(u32 *)(systemWork->sharedBuffer + 0xc) == 1) return 0;
    DC_InvalidateRange(systemWork->sharedBuffer + 0x3c, 4);
    return (*(u16 *)(systemWork->sharedBuffer + 0x3c) + 0x1f) & ~0x1f;
}
