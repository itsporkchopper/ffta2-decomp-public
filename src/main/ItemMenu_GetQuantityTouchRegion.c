#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u8 *quantitySelector; u8 b1c; } gItemMenuControlStateStorage;
extern s32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern s32 HitRects_FindAt(void *hitRects, u32 x, u32 y, s32 c);
s32 ItemMenu_GetQuantityTouchRegion(void)
{
    u8 touchPosition[2];
    if (Touch_GetPos(&touchPosition[1], &touchPosition[0]) == 0) {
        return -1;
    }
    return HitRects_FindAt(gItemMenuControlStateStorage.quantitySelector + 0x7c, touchPosition[1], touchPosition[0], 8);
}
