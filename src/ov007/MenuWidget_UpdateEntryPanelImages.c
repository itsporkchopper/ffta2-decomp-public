#include "types.h"

typedef struct MenuWidgetPanelElementVisibilityAccess {
    u32 pad[2];
    u32 lo : 22;
    volatile u32 visible : 1;
    u32 hi : 9;
} MenuWidgetPanelElementVisibilityAccess;

typedef struct MenuWidgetPanelVisibilityGroup {
    u32 visibilityBit;
    u8 *elementListDescriptor;
} MenuWidgetPanelVisibilityGroup;

extern u8 *SystemData_GetMenuEntryDefinition(u32 entryId);
extern MenuWidgetPanelElementVisibilityAccess *UiElement_FindById(void *elements, u32 elementId);
extern void UiImage_SetTextureRectIndex(MenuWidgetPanelElementVisibilityAccess *imageElement, u32 rectIndex);
extern void UiImage_SetPaletteIndex(MenuWidgetPanelElementVisibilityAccess *imageElement, u32 paletteIndex);
extern void MenuWidget_SetElementListVisibility(u8 *ownerWindow, u8 *elementIds, u32 elementCount, u32 visible);
extern u32 MenuWidget_GetEntryDisplayVariant(u32 entryId);
extern u8 (gMenuWidgetPanelImagePresets)[];
extern u8 (gMenuWidgetPanelImageElementIds)[];
extern MenuWidgetPanelVisibilityGroup (gMenuWidgetPanelVisibilityPresets)[][3];
extern u8 (gMenuWidgetPanelDisplayVariantTextureRectIndexBase)[];
extern u8 (gMenuWidgetPanelDisplayVariantPaletteIndexBase)[];
extern u8 (gMenuWidgetResourceSource)[];

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#pragma opt_propagation off
#define G(id) UiElement_FindById(window + 0x24, id)

void MenuWidget_UpdateEntryPanelImages(u8 *window, s32 displayFlag)
{
    u32 zeroFlag;
    MenuWidgetPanelElementVisibilityAccess *imageElement;
    MenuWidgetPanelElementVisibilityAccess *variantImage;
    MenuWidgetPanelVisibilityGroup *visibilityGroups;
    s32 imagePresetAddress;
    u8 *imageElementIds;
    s32 presetIndex;
    s32 r5;
    u32 displayVariant;

    r5 = window[0x84];
    if (r5 == 4) {
        if (SystemData_GetMenuEntryDefinition(*(u16 *)(window + 0x86))[0] == 4) {
            r5 = 6;
        }
    }
    presetIndex = 0;
    imageElementIds = gMenuWidgetPanelImageElementIds;
    goto c1;
b1:
    imagePresetAddress = (s32)(gMenuWidgetPanelImagePresets + r5 * 4);
    imageElement = G(imageElementIds[presetIndex]);
    if (displayFlag != 0) {
        u32 imagePresetValue = *(u8 *)(presetIndex + imagePresetAddress);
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
    visibilityGroups = gMenuWidgetPanelVisibilityPresets[r5];
    presetIndex = 0;
    zeroFlag = presetIndex;
    goto c2;
b2:
    {
        u8 *descriptor = visibilityGroups[presetIndex].elementListDescriptor;
        u32 visibilityFlag = displayFlag != 0 ? visibilityGroups[presetIndex].visibilityBit : zeroFlag;
        u32 elementCount = descriptor[0];
        descriptor += 2;
        MenuWidget_SetElementListVisibility(window, descriptor, elementCount, visibilityFlag);
    }
    presetIndex++;
c2:
    if (presetIndex < 3) goto b2;
    G(0x3f)->visible = 0;
    variantImage = G(0x3e);
    switch (r5) {
    case 0: case 7:
        r5 = 0;
        break;
    default:
        displayVariant = MenuWidget_GetEntryDisplayVariant(*(u16 *)(window + 0x86));
        if (displayVariant == 0) r5 = 0; else r5 = 1;
        break;
    }
    variantImage->visible = r5;
    if (r5 != 0) {
        UiImage_SetTextureRectIndex(variantImage, gMenuWidgetPanelDisplayVariantTextureRectIndexBase[displayVariant]);
        UiImage_SetPaletteIndex(variantImage, gMenuWidgetPanelDisplayVariantPaletteIndexBase[displayVariant]);
    }
    imageElement = G(gMenuWidgetPanelImageElementIds[0]);
    { s32 firstImageVisible; switch (r5) { default: firstImageVisible = 0; break; case 0: firstImageVisible = 1; } imageElement->visible = firstImageVisible; }
    if (gMenuWidgetResourceSource[0] == 2) {
        G(0x3d)->visible = 0;
    }
}
