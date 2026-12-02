#include "types.h"
extern s32 UiTextPanel_GetIdBySelectors(s32 horizontalGroupIndex, s32 verticalSlotIndex);
extern s32 UiTextPanel_GetStateById();
BOOL Battle_AreUnitTextPanelsInactive(void)
{
    u8 i = 0;
    s32 horizontalGroupIndex = 0, horizontalGroupIndexCopy;
    horizontalGroupIndexCopy = horizontalGroupIndex;
    goto cond;
body:
    if (UiTextPanel_GetStateById(UiTextPanel_GetIdBySelectors(horizontalGroupIndex, i)) != 0) {
        if (UiTextPanel_GetStateById(UiTextPanel_GetIdBySelectors(horizontalGroupIndexCopy, i)) != 6) {
            return 0;
        }
    }
    i++;
cond:
    if (i < 3) goto body;
    return 1;
}
