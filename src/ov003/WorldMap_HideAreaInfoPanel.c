#include "types.h"
extern u8 *gWorldMap;
extern void WorldMap_SetAreaInfoPanelVisible(u32 a);
extern u32 UiElement_FindById(u8 *a, u32 b);
extern void UiText_SetString(u32 a, u32 b, u32 c);
extern void UiText_Clear(u32 a);
void WorldMap_HideAreaInfoPanel(void)
{
    u32 r;
    *(u8 *)(gWorldMap + 0x8393) = 0;
    WorldMap_SetAreaInfoPanelVisible(0);
    r = UiElement_FindById(*(u8 **)(gWorldMap + 0x168) + 0x24, 4);
    UiText_SetString(r, 0, 0);
    UiText_Clear(r);
    r = UiElement_FindById(*(u8 **)(gWorldMap + 0x168) + 0x24, 5);
    UiText_SetString(r, 0, 0);
    UiText_Clear(r);
    r = UiElement_FindById(*(u8 **)(gWorldMap + 0x168) + 0x24, 6);
    UiText_SetString(r, 0, 0);
    UiText_Clear(r);
}
