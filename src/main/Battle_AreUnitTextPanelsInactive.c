#include "types.h"
extern s32 UiTextPanel_GetIdBySelectors(s32 a, s32 b);
extern s32 UiTextPanel_GetStateById();
BOOL Battle_AreUnitTextPanelsInactive(void)
{
    u8 i = 0;
    s32 a = 0, b;
    b = a;
    goto cond;
body:
    if (UiTextPanel_GetStateById(UiTextPanel_GetIdBySelectors(a, i)) != 0) {
        if (UiTextPanel_GetStateById(UiTextPanel_GetIdBySelectors(b, i)) != 6) {
            return 0;
        }
    }
    i++;
cond:
    if (i < 3) goto body;
    return 1;
}
