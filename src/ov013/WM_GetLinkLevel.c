#include "types.h"

typedef struct {
    u8 pad[4];
    u8 *sharedBuffer;
} WmSystemWorkView;

extern WmSystemWorkView *WMi_GetSystemWork(void);
extern s32 WMi_CheckInitialized(void);
extern void DC_InvalidateRange(void *p, u32 n);

u16 WM_GetLinkLevel(void)
{
    WmSystemWorkView *systemWork = WMi_GetSystemWork();
    if (WMi_CheckInitialized() != 0) return 0;
    DC_InvalidateRange(systemWork->sharedBuffer, 2);
    switch (*(u16 *)systemWork->sharedBuffer) {
    case 9:
        DC_InvalidateRange(systemWork->sharedBuffer + 0x182, 2);
        if (*(u16 *)(systemWork->sharedBuffer + 0x182) == 0) return 0;
    case 10:
    case 11:
        DC_InvalidateRange(systemWork->sharedBuffer + 0xbc, 2);
        return *(u16 *)(systemWork->sharedBuffer + 0xbc);
    default:
        return 0;
    }
}
