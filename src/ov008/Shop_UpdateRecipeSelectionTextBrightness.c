#include "types.h"

extern BOOL func_ov008_02137690(void);
extern void UiTextPanel_SetNormalBrightnessById(u32 a, u32 b);

void Shop_UpdateRecipeSelectionTextBrightness(void)
{
    if (func_ov008_02137690()) {
        UiTextPanel_SetNormalBrightnessById(0x4b, 1);
    } else {
        UiTextPanel_SetNormalBrightnessById(0x4b, 0);
    }
}
