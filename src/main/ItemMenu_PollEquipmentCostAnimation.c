#include "types.h"

extern BOOL UiWindow_IsNumericWindowAnimationComplete(s32 windowKind);

BOOL ItemMenu_PollEquipmentCostAnimation(void)
{
    return UiWindow_IsNumericWindowAnimationComplete(3);
}
