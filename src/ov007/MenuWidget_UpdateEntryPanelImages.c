#include "entry_data.h"
#include "menu_widget_kinds.h"
#include "menu_widget_display_presets.h"
#include "menu_widget_visibility_preset.h"


extern volatile UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiImage_SetTextureRectIndex(volatile UiElement *imageElement, u32 rectIndex);
extern void UiImage_SetPaletteIndex(volatile UiElement *imageElement, u32 paletteIndex);
extern void MenuWidget_SetElementListVisibility(UiObj *ownerWindow, const u16 *elementIds, s32 elementCount, u32 visible);
extern u32 MenuWidget_GetEntryDisplayVariant(u32 entryId);
extern u8 (gMenuWidgetPanelDisplayVariantTextureRectIndexBase)[];
extern u8 (gMenuWidgetPanelDisplayVariantPaletteIndexBase)[];
extern u8 (gMenuWidgetResourceSource)[];

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#pragma opt_propagation off
#define PANEL_ELEMENT(id) UiElement_FindById(&window->widget.object.elementStorage, id)

void MenuWidget_UpdateEntryPanelImages(MenuWidgetContentPanel *window, s32 displayFlag)
{
    u32 hiddenVisibilityBit;
    volatile UiElement *imageElement;
    volatile UiElement *variantImage;
    const MenuWidgetVisibilityGroup *visibilityGroups;
    s32 imagePresetAddress;
    const u8 *imageElementIds;
    s32 presetIndex;
    s32 r5;
    u32 displayVariant;

    r5 = window->menuKind;
    if (r5 == 4) {
        if (SystemData_GetMenuEntryDefinition(window->contentId)->entryKind == 4) {
            r5 = 6;
        }
    }
    presetIndex = 0;
    imageElementIds = gMenuWidgetPanelImageElementIds;
    goto c1;
b1:
    imagePresetAddress = (s32)gMenuWidgetPanelImagePresets[r5].elementActions;
    imageElement = PANEL_ELEMENT(imageElementIds[presetIndex]);
    if (displayFlag != 0) {
        u32 imagePresetValue = *(const u8 *)(presetIndex + imagePresetAddress);
        switch (imagePresetValue) {
        case 0xfe:
            imageElement->visible = 1;
            break;
        case 0xff:
            imageElement->visible = 0;
            break;
        default:
            imageElement->visible = 1;
            UiImage_SetTextureRectIndex(imageElement, imagePresetValue);
            break;
        }
    } else {
        imageElement->visible = 0;
    }
    presetIndex++;
c1:
    if (presetIndex < 4) goto b1;
    visibilityGroups = gMenuWidgetPanelVisibilityPresets[r5].groups;
    presetIndex = 0;
    hiddenVisibilityBit = presetIndex;
    goto c2;
b2:
    {
        const u8 *elementListCursor = visibilityGroups[presetIndex].elementListDescriptor;
        u32 visibilityFlag = displayFlag != 0 ? visibilityGroups[presetIndex].visibilityBit : hiddenVisibilityBit;
        u32 elementCount = elementListCursor[0];
        elementListCursor += 2;
        MenuWidget_SetElementListVisibility(&window->widget.object, (const u16 *)elementListCursor, elementCount, visibilityFlag);
    }
    presetIndex++;
c2:
    if (presetIndex < 3) goto b2;
    PANEL_ELEMENT(0x3f)->visible = 0;
    variantImage = PANEL_ELEMENT(0x3e);
    switch (r5) {
    case 0: case 7:
        r5 = 0;
        break;
    default:
        displayVariant = MenuWidget_GetEntryDisplayVariant(window->contentId);
        if (displayVariant == 0) r5 = 0; else r5 = 1;
        break;
    }
    variantImage->visible = r5;
    if (r5 != 0) {
        UiImage_SetTextureRectIndex(variantImage, gMenuWidgetPanelDisplayVariantTextureRectIndexBase[displayVariant]);
        UiImage_SetPaletteIndex(variantImage, gMenuWidgetPanelDisplayVariantPaletteIndexBase[displayVariant]);
    }
    imageElement = PANEL_ELEMENT(gMenuWidgetPanelImageElementIds[0]);
    { s32 firstImageVisible; switch (r5) { default: firstImageVisible = 0; break; case 0: firstImageVisible = 1; } imageElement->visible = firstImageVisible; }
    if (gMenuWidgetResourceSource[0] == 2) {
        PANEL_ELEMENT(0x3d)->visible = 0;
    }
}
