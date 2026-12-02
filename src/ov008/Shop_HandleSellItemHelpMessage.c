#include "ui_transition_preset.h"
#include "ui_element.h"

const UiTransitionPreset gShopSellItemHelpTransitions = {{
    {15, 0, 96, 0, 0},
    {6, 0, 96, 0, 0},
}};


typedef struct {
    u8 pad[0x24];
    u8 f24[0x64];
    u32 firstSegmentElement;
    u32 secondSegmentElement;
    u32 thirdSegmentElement;
} O;
extern u32 ItemMenu_GetSharedLayoutResource(void);
extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, u32 resourceArg, u32 layoutId, void *parentObject);
extern void UiObj_SetRect(O *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(O *object, UiTransitionPreset *descriptors);
extern u32 UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiObj_ShowTree(O *treeCursor);
extern void ItemMenu_ShowHelpNumericWindow(u32 xPlacementOperand, s32 yPlacementOperand);
extern u32 Stub_ReturnZero(O *o, u32 a);
extern void Shop_UpdateSellItemHelpText(O *o);

static inline UiLayoutHeader *getr(O *x, u32 t)
{
    if (x == 0) {
        return 0;
    }
    return UiElements_BuildFromLayout(x->f24, t, 0x14, x);
}

u32 Shop_HandleSellItemHelpMessage(O *object, u32 *msg)
{
    switch (*msg) {
    case 1: {
        UiLayoutHeader *layoutHeader;
        UiTransitionPreset transitionDescriptors;
        u32 sharedLayoutResource = ItemMenu_GetSharedLayoutResource();
        layoutHeader = getr(object, sharedLayoutResource);
        UiObj_SetRect(object, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        transitionDescriptors = gShopSellItemHelpTransitions;
        UiObj_ConfigureTransitions(object, &transitionDescriptors);
        object->firstSegmentElement = UiElement_FindById(object->f24, 0xa);
        object->secondSegmentElement = UiElement_FindById(object->f24, 0xb);
        object->thirdSegmentElement = UiElement_FindById(object->f24, 0xc);
        UiObj_ShowTree(object);
        break;
    }
    case 5:
        ItemMenu_ShowHelpNumericWindow(0, -0x3d);
        break;
    case 8:
        Shop_UpdateSellItemHelpText(object);
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
