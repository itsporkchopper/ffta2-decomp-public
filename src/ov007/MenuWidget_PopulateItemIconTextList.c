#include "menu_widget_kinds.h"
#include "entry_data.h"

extern u8 gMenuWidgetItemIconTextListDisplayVariantTextureRectIndexBase[];
extern u8 gMenuWidgetItemIconTextListDisplayVariantPaletteIndexBase[];
extern u32 MenuWidget_IsEntryFlagSet(u32 entryId);
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiText_SetMessage(UiElement *textElement, u32 messageId, u32 b);
extern void UiElement_SetVisibleWithChildren(UiElement *element, u32 visible);
extern void UiNumber_SetValue(UiElement *numberElement, u32 formatFlags, u32 value);
extern u32 MenuWidget_GetEntryDisplayVariant(u32 entryId);
extern void UiImage_SetTextureRectIndex(UiElement *imageElement, u32 textureRectIndex);
extern void UiImage_SetPaletteIndex(UiElement *imageElement, u32 paletteIndex);
extern void MenuWidget_GetEntryResultValues(u32 entryId, MenuWidgetEntryResultValues *resultValuesOut, u32 includeFourthResult);
extern void UiList_ConfigureGrid(UiList *listWidget, s32 columnCount, u32 itemCount, u32 skipViewRefresh);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
void MenuWidget_PopulateItemIconTextList(MenuWidgetItemIconTextList *window, u32 entryId)
{
    MenuWidgetEntryResultValues entryResultValues;
    u32 on = 1;
    u32 r5;
    u32 a6 = 0;
    UiElement *element;
    UiElement *e2;
    MenuWidgetItemIconTextRow *rows;
    s32 resultIndex;

    window->entryId = entryId;
    if (entryId == MENU_WIDGET_ITEM_ICON_TEXT_LIST_NO_ENTRY) {
        on = 0;
    } else {
        a6 = MenuWidget_IsEntryFlagSet(entryId);
    }
    r5 = (u32)SystemData_GetMenuEntryDefinition(entryId);
    element = UiElement_FindById(&window->widget.object.elementStorage, 0xf);
    element->visible = on;
    if (on) {
        UiText_SetMessage(element, (u16)(entryId + 0x1770), 0);
    }
    element = UiElement_FindById(&window->widget.object.elementStorage, 0x14);
    element->visible = on;
    e2 = UiElement_FindById(&window->widget.object.elementStorage, 0x11);
    UiElement_SetVisibleWithChildren(e2, (u8)on);
    if (on) {
        UiNumber_SetValue(e2, 0, ((MenuEntryDefinition *)r5)->unk_02);
    }
    e2 = UiElement_FindById(&window->widget.object.elementStorage, 0x10);
    r5 = MenuWidget_GetEntryDisplayVariant(entryId);
    on = (r5 == 0) ? 0 : (on = 0, 1);
    e2->visible = on;
    if (on) {
        UiImage_SetTextureRectIndex(e2, gMenuWidgetItemIconTextListDisplayVariantTextureRectIndexBase[(u32)r5]);
        UiImage_SetPaletteIndex(e2, gMenuWidgetItemIconTextListDisplayVariantPaletteIndexBase[(u32)r5]);
    }
    element = UiElement_FindById(&window->widget.object.elementStorage, 0x19);
    element->visible = (on && a6 != 0);
    element = UiElement_FindById(&window->widget.object.elementStorage, 9);
    element->visible = 0;
    window->rowCount = 0;
    if (on) {
        MenuWidget_GetEntryResultValues(window->entryId, &entryResultValues, 0);
        resultIndex = 0;
        goto cond;
    body:
        rows = window->rows;
        {
            MenuWidgetItemIconTextRow *row = &rows[window->rowCount];
            a6 = *(u16 *)((u8 *)entryResultValues.entries + resultIndex * 4);
            row->messageId = a6 + 0x2af8;
            a6 = *(u16 *)((u8 *)entryResultValues.entries + resultIndex * 4);
            row->itemId = a6;
            row->iconMode = 1;
            e2 = (UiElement *)&entryResultValues.entries[0].code;
            row->entryCode = ((u8 *)e2)[resultIndex * 4];
            resultIndex++;
            window->rowCount = window->rowCount + 1;
        }
    cond:
        if (resultIndex < entryResultValues.entryCount) goto body;
    }
    UiList_ConfigureGrid(window->rowList, window->rowList->columnCount, window->rowCount, 0);
}
