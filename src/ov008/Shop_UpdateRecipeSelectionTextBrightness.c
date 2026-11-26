#include "types.h"

extern BOOL Shop_HasSelectedPreviewIngredient(void);
extern void UiTextPanel_SetNormalBrightnessById(u32 a, u32 b);

void Shop_UpdateRecipeSelectionTextBrightness(void)
{
    if (Shop_HasSelectedPreviewIngredient()) {
        UiTextPanel_SetNormalBrightnessById(0x4b, 1);
    } else {
        UiTextPanel_SetNormalBrightnessById(0x4b, 0);
    }
}
