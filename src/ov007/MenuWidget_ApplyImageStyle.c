#include "entry_data.h"
#include "menu_widget_display_presets.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

extern void UiImage_SetTextureRectIndex(u32 imageElement, u32 textureRectIndex);
extern void UiImage_SetPaletteIndex(u32 imageElement, u32 paletteIndex);

void MenuWidget_ApplyImageStyle(u32 imageElement, u32 messageImageId, u32 i)
{
    const MenuWidgetImageStyleMapping *styleMappings;
    MenuMessageImageRecord *messageImage;
    messageImage = SystemData_GetMenuMessageImageRecord(messageImageId);
    if (messageImage == 0) {
        return;
    }
    i = 0;
    styleMappings = gMenuWidgetImageStyleMappings;
    goto cond;
body:
    {
        const MenuWidgetImageStyleMapping *styleMapping = &styleMappings[i];
        if (messageImage->category == styleMapping->category) {
            UiImage_SetTextureRectIndex(imageElement, styleMapping->textureRectIndex);
            UiImage_SetPaletteIndex(imageElement, styleMapping->paletteIndex);
        }
    }
    i++;
cond:
    if (i < 9) goto body;
}
