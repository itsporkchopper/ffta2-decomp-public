#include "types.h"
extern u8 *gWorldMap;
extern void UiObj_SetVisible(u32 a, u32 b);
extern void HitRects_SetEnabled(u8 *a, u32 b);
void WorldMap_SetMenuButtonVisible(u32 a)
{
    UiObj_SetVisible(*(u32 *)(gWorldMap + 0x174), a);
    HitRects_SetEnabled(*(u8 **)(gWorldMap + 0x174) + 0x7c, a & 0xff);
}
