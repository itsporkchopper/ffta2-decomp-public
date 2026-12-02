#include "menu_widget_kinds.h"
extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern s32 HitRects_FindAt(u8 *hitRects, u32 x, u32 y, u32 flagMask);
extern void Touch_SuppressRelease(void);
void MenuWidget_MapTouchHitToPadInput(MenuWidgetCompositeMenu *owner, u16 *pressedInput, u16 *repeatInput, u16 buttonBits)
{
    u32 touchFlags;
    u8 touchPosition[2];
    MenuWidgetHitRegion *hitRegion;

    touchFlags = Touch_GetFlags();
    if (owner == 0 || (hitRegion = owner->hitRegion) == 0) return;
    if ((touchFlags & 0xc) == 0) return;
    if (Touch_GetPos(touchPosition + 1, touchPosition) == 0) return;
    if (HitRects_FindAt(hitRegion->hitRects, touchPosition[1], touchPosition[0], 2) < 0) return;
    if (touchFlags & 4) {
        *pressedInput = buttonBits;
        *repeatInput = *pressedInput;
    } else {
        *repeatInput = buttonBits;
    }
    Touch_SuppressRelease();
}
