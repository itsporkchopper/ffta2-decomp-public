#include "types.h"

typedef struct Src { u8 pad[5]; u8 n; struct { u16 v; u8 b; u8 c; } e[4]; } Src;
typedef struct MenuWidgetItemIconTextRow { u16 messageId; u16 itemId; u8 iconMode; u8 d; } MenuWidgetItemIconTextRow;
typedef struct MenuWidgetItemListElementVisibilityPrefixView { u32 pad[2]; u32 pad2 : 22; u32 visible : 1; } MenuWidgetItemListElementVisibilityPrefixView;

extern u8 gMenuWidgetItemIconTextListDisplayVariantTextureRectIndexBase[];
extern u8 gMenuWidgetItemIconTextListDisplayVariantPaletteIndexBase[];
extern u32 MenuWidget_IsEntryFlagSet(u32 entryId);
extern u8 *SystemData_GetMenuEntryDefinition(u32 entryId);
extern MenuWidgetItemListElementVisibilityPrefixView *UiElement_FindById(u8 *elementStorage, u32 elementId);
extern void UiText_SetMessage(MenuWidgetItemListElementVisibilityPrefixView *textElement, u32 messageId, u32 b);
extern void UiElement_SetVisibleWithChildren(MenuWidgetItemListElementVisibilityPrefixView *element, u32 visible);
extern void UiNumber_SetValue(MenuWidgetItemListElementVisibilityPrefixView *numberElement, u32 formatFlags, u32 value);
extern u32 MenuWidget_GetEntryDisplayVariant(u32 entryId);
extern void UiImage_SetTextureRectIndex(MenuWidgetItemListElementVisibilityPrefixView *imageElement, u32 textureRectIndex);
extern void UiImage_SetPaletteIndex(MenuWidgetItemListElementVisibilityPrefixView *imageElement, u32 paletteIndex);
extern void MenuWidget_GetEntryResultValues(u32 entryId, u8 *resultValuesOut, u32 includeFourthResult);
extern void UiList_ConfigureGrid(u32 listWidget, s32 columnCount, u32 itemCount, u32 skipViewRefresh);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
void MenuWidget_PopulateItemIconTextList(u8 *window, u32 entryId)
{
    u8 entryResultValues[0x20];
    u32 on = 1;
    u32 r5;
    u32 a6 = 0;
    MenuWidgetItemListElementVisibilityPrefixView *element;
    MenuWidgetItemListElementVisibilityPrefixView *e2;
    MenuWidgetItemIconTextRow *rows;
    s32 resultIndex;

    *(u16 *)(window + 0x84) = entryId;
    if (entryId == 0xffff) {
        on = 0;
    } else {
        a6 = MenuWidget_IsEntryFlagSet(entryId);
    }
    r5 = (u32)SystemData_GetMenuEntryDefinition(entryId);
    element = UiElement_FindById(window + 0x24, 0xf);
    element->visible = on;
    if (on) {
        UiText_SetMessage(element, (u16)(entryId + 0x1770), 0);
    }
    element = UiElement_FindById(window + 0x24, 0x14);
    element->visible = on;
    e2 = UiElement_FindById(window + 0x24, 0x11);
    UiElement_SetVisibleWithChildren(e2, (u8)on);
    if (on) {
        UiNumber_SetValue(e2, 0, ((u8 *)r5)[2]);
    }
    e2 = UiElement_FindById(window + 0x24, 0x10);
    r5 = MenuWidget_GetEntryDisplayVariant(entryId);
    on = (r5 == 0) ? 0 : (on = 0, 1);
    e2->visible = on;
    if (on) {
        UiImage_SetTextureRectIndex(e2, gMenuWidgetItemIconTextListDisplayVariantTextureRectIndexBase[(u32)r5]);
        UiImage_SetPaletteIndex(e2, gMenuWidgetItemIconTextListDisplayVariantPaletteIndexBase[(u32)r5]);
    }
    element = UiElement_FindById(window + 0x24, 0x19);
    element->visible = (on && a6 != 0);
    element = UiElement_FindById(window + 0x24, 9);
    element->visible = 0;
    window[0x86] = 0;
    if (on) {
        MenuWidget_GetEntryResultValues(*(u16 *)(window + 0x84), entryResultValues, 0);
        resultIndex = 0;
        goto cond;
    body:
        rows = (MenuWidgetItemIconTextRow *)(window + 0x88);
        {
            MenuWidgetItemIconTextRow *row = (MenuWidgetItemIconTextRow *)((u8 *)rows + window[0x86] * 6);
            a6 = *(u16 *)(entryResultValues + 6 + resultIndex * 4);
            row->messageId = a6 + 0x2af8;
            a6 = *(u16 *)(entryResultValues + 6 + resultIndex * 4);
            row->itemId = a6;
            row->iconMode = 1;
            e2 = (MenuWidgetItemListElementVisibilityPrefixView *)(entryResultValues + 8);
            row->d = ((u8 *)e2)[resultIndex * 4];
            resultIndex++;
            window[0x86] = window[0x86] + 1;
        }
    cond:
        if (resultIndex < entryResultValues[5]) goto body;
    }
    UiList_ConfigureGrid(*(u32 *)(window + 0xac), *(s16 *)(*(u8 **)(window + 0xac) + 0x9e), window[0x86], 0);
}
