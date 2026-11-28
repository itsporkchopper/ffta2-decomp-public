#include "types.h"

extern void MenuWidget_SetMaskedIconListScrollOffset(u32 maskedIconList);
extern void MenuWidget_SetListHostScrollOffset(u32 listHost, s32 offsetX, s32 offsetY);
extern void MenuWidget_SetScrollIndicatorVisibility(u32 scrollIndicator, u32 indicatorIndex, u32 visible);
extern void MenuWidget_SetOscillatingCellOverlayOrigin(u32 cellOverlay, s32 originX, s32 originY);
extern void MenuWidget_SetCellOverlayOrigin(u32 cellOverlay, s32 originX, s32 originY);

void MenuWidget_ApplyGridScrollOffset(u8 *grid, s32 offsetX, s32 offsetY)
{
    s32 scrollX;
    s32 scrollY;
    MenuWidget_SetMaskedIconListScrollOffset(*(u32 *)(grid + 0x720));
    MenuWidget_SetListHostScrollOffset(*(u32 *)(grid + 0x724), offsetX, offsetY);
    scrollX = -offsetX;
    scrollY = -offsetY;
    MenuWidget_SetScrollIndicatorVisibility(*(u32 *)(grid + 0x70c), 0, scrollX > *(s16 *)(grid + 0x6d0));
    MenuWidget_SetScrollIndicatorVisibility(*(u32 *)(grid + 0x70c), 1, scrollX < *(s16 *)(grid + 0x6d4));
    MenuWidget_SetScrollIndicatorVisibility(*(u32 *)(grid + 0x70c), 2, scrollY > *(s16 *)(grid + 0x6d2));
    MenuWidget_SetScrollIndicatorVisibility(*(u32 *)(grid + 0x70c), 3, scrollY < *(s16 *)(grid + 0x6d6));
    *(s16 *)(grid + 0x706) = scrollX;
    *(s16 *)(grid + 0x708) = scrollY;
    if (*(u32 *)(grid + 0x720) != 0 && *(u32 *)(grid + 0x718) != 0) {
        MenuWidget_SetOscillatingCellOverlayOrigin(*(u32 *)(grid + 0x718), offsetX, offsetY);
        MenuWidget_SetCellOverlayOrigin(*(u32 *)(grid + 0x71c), offsetX, offsetY);
    }
}
