#include "types.h"
extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *a, u8 *b);
extern s32 HitRects_FindAt(u8 *a, u32 b, u32 c, u32 d);
extern void Touch_SuppressRelease(void);
void MenuWidget_MapTouchHitToPadInput(u8 *owner, u16 *pressedInput, u16 *repeatInput, u16 buttonBits)
{
    u32 touchFlags;
    u8 touchPosition[2];
    u8 *b;

    touchFlags = Touch_GetFlags();
    b = owner;
    if (b == 0 || (b = *(u8 **)(b + 0xf4)) == 0) return;
    if ((touchFlags & 0xc) == 0) return;
    if (Touch_GetPos(touchPosition + 1, touchPosition) == 0) return;
    if (HitRects_FindAt(b + 0x84, touchPosition[1], touchPosition[0], 2) < 0) return;
    if (touchFlags & 4) {
        *pressedInput = buttonBits;
        *repeatInput = *pressedInput;
    } else {
        *repeatInput = buttonBits;
    }
    Touch_SuppressRelease();
}
