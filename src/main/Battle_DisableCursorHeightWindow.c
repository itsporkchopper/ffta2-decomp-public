#include "types.h"
typedef struct { u8 pad[0xc930]; u32 f930; } G;
extern G *Battle_GetContext(void);
extern s32 UiWindow_GetFixedPointValueState(void);
extern void UiWindow_HideFixedPointValue(void);
void Battle_DisableCursorHeightWindow(void)
{
    Battle_GetContext()->f930 &= ~2;
    if (UiWindow_GetFixedPointValueState() == 6) return;
    if (UiWindow_GetFixedPointValueState() == 0) return;
    UiWindow_HideFixedPointValue();
}
