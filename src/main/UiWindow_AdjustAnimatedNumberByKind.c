#include "types.h"
extern u8 *UiWindow_FindNumericWindowByKind();
extern void UiWindow_AdjustAnimatedNumber(u8 *o, s32 d, s32 e);
void UiWindow_AdjustAnimatedNumberByKind(s32 a, s32 d)
{
    u8 *o = UiWindow_FindNumericWindowByKind(a);
    if (o == 0) {
        return;
    }
    UiWindow_AdjustAnimatedNumber(o, d, 0);
}
