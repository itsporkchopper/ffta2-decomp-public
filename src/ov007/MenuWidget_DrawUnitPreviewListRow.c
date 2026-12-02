#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "menu_widget_kinds.h"
#include "sprite_instance.h"
extern u16 gMenuWidgetUnitPreviewIndicatorElementIds[];
extern u8 gMenuWidgetResourceSource[];
extern UiElement *UiElement_FindById(void *elements, u32 elementId);
extern void UiElement_SetVisibleWithChildren(void *element, u8 visible);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern void UiText_SetMessage(void *textElement, u32 messageId, u32 c);
extern void UiNumber_SetValue(void *numberElement, u32 formatFlags, u32 value);
extern u32 MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(u32 entryId);
extern SpriteInstance *UnitActor_GetRenderInstanceByUnit(u32 unit);
extern u32 Msg_GetString(u32 messageId, u32 stringOut, void *out2);
extern u32 Text_GetSizeWithTerminator(u32 encodedText);
extern void Text_ConcatFirstSegments(void *destination, u32 firstText, u32 secondText);
extern void UiText_SetString(void *textElement, u32 encodedText, u32 c);
extern void UiImage_SetTextureRectIndex(void *imageElement, u32 rectIndex);

u32 MenuWidget_DrawUnitPreviewListRow(MenuWidgetContentLists *window, void *rowElements, u32 unused, s32 rowIndex) {
    UiElement *unitTextAnchor;
    UiElement *rowElement;
    u32 textAux;
    MenuWidgetContentPreviewEntry *entry;
    UiElement *r5;
    UiElement *textElement;
    UiElement *emptyTextAnchor;
    u32 elementVisible;
    s32 indicatorIndex;
    if (!window->viewFlags.contentViewEnabled) {
        return 0;
    }
    if (window->viewIndex != 3) {
        return 0;
    }
    entry = 0;
    if (rowIndex < window->previewCount) {
        entry = &window->previewEntries[rowIndex];
    }
    unitTextAnchor = UiElement_FindById(rowElements, 0x20);
    unitTextAnchor->visible = 0;
    emptyTextAnchor = UiElement_FindById(rowElements, 0x21);
    emptyTextAnchor->visible = 0;
    textElement = UiElement_FindById(rowElements, 0x17);
    { u32 nameTextVisible; switch (window->viewFlags.contentElementsHidden) { default: nameTextVisible = 0; break; case 0: nameTextVisible = 1; } textElement->visible = nameTextVisible; }
    rowElement = UiElement_FindById(rowElements, 0);
    elementVisible = entry ? 1 : 0;
    if (window->viewFlags.contentElementsHidden) {
        elementVisible = 0;
    }
    UiElement_SetVisibleWithChildren(rowElement, elementVisible);
    elementVisible = 0;
    r5 = UiElement_FindById(rowElements, 0x13);
    rowElement = UiElement_FindById(rowElements, 0x14);
    if (entry != 0) {
        if (entry->units[0] != 0) {
            textElement->x = unitTextAnchor->x;
            textElement->y = unitTextAnchor->y;
            UiText_SetMessage(textElement, (u16)Unit_GetProperty(entry->units[0], 9), elementVisible);
            UiNumber_SetValue(rowElement, elementVisible, Unit_GetProperty(entry->units[0], 0xe));
            elementVisible = 1;
        } else {
            textElement->x = emptyTextAnchor->x;
            textElement->y = emptyTextAnchor->y;
            if (MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(entry->entryId) != 0) {
                UiText_SetMessage(textElement, 0x430f, elementVisible);
            } else if (gMenuWidgetResourceSource[0] == 2) {
                UiText_SetMessage(textElement, 0x42a3, elementVisible);
            } else {
                textElement->visible = 0;
            }
        }
    }
    if (window->viewFlags.contentElementsHidden) {
        elementVisible = 0;
    }
    r5->visible = elementVisible;
    if (elementVisible == 0) {
        UiElement_SetVisibleWithChildren(rowElement, elementVisible);
    }
    if (entry != 0 && window->previewUnits[rowIndex] != 0) {
        SpriteInstance *renderInstance = UnitActor_GetRenderInstanceByUnit(window->previewUnits[rowIndex]);
        UiList *listOrigin = window->previewList;
        s32 previewRenderX = window->mapViewX + listOrigin->object.x;
        if (rowIndex % 2 == 0) previewRenderX += 0xe;
        else previewRenderX += 0x14;
        renderInstance->projectedX = previewRenderX;
        renderInstance->projectedY = window->mapViewY + listOrigin->object.y + window->previewRowStepY * (rowIndex + 1) - 0x10;
        if (window->flags.ready) {
            renderInstance->projectedZBits = rowIndex;
        } else {
            renderInstance->projectedZBits = 0;
        }
    }
    r5 = 0;
    if (entry != 0 && window->menuKind == 5) {
        if (MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(entry->entryId) == 0) {
            r5 = (UiElement *)1;
        }
    }
    elementVisible = 0;
    textElement = UiElement_FindById(rowElements, 0x18);
    if (entry != 0) {
        u32 prefixString, entryString, n5, entryStringSize;
        if (r5) {
            prefixString = Msg_GetString(0x42a2, 0, &textAux);
        } else {
            prefixString = Msg_GetString(0x42a4, 0, &textAux);
        }
        entryString = Msg_GetString((u16)(entry->messageOffset + 0xfa0), 0, 0);
        r5 = (UiElement *)Text_GetSizeWithTerminator(prefixString);
        entryStringSize = Text_GetSizeWithTerminator(entryString);
        if ((u32)r5 + entryStringSize > 0x3e) {
            UiText_SetString(textElement, prefixString, textAux);
        } else {
            Text_ConcatFirstSegments(window->previewRowText, prefixString, entryString);
            UiText_SetString(textElement, (u32)window->previewRowText, textAux);
        }
        elementVisible = 1;
    }
    if (window->viewFlags.contentElementsHidden) {
        elementVisible = 0;
    }
    textElement->visible = elementVisible;
    rowElement = UiElement_FindById(rowElements, 0x19);
    elementVisible = entry ? 1 : 0;
    if (window->viewFlags.contentElementsHidden) {
        elementVisible = 0;
    }
    UiElement_SetVisibleWithChildren(rowElement, elementVisible);
    if (entry != 0) {
        indicatorIndex = 0;
        goto cond;
    body:
        r5 = UiElement_FindById(rowElements, gMenuWidgetUnitPreviewIndicatorElementIds[indicatorIndex]);
        elementVisible = 0;
        if (indicatorIndex < entry->indicatorCount) {
            UiImage_SetTextureRectIndex(r5, indicatorIndex < entry->unitCount ? 0x44 : 0x45);
            elementVisible = 1;
        }
        if (window->viewFlags.contentElementsHidden) {
            elementVisible = 0;
        }
        r5->visible = elementVisible;
        indicatorIndex++;
    cond:
        if (indicatorIndex < 6) goto body;
    }
    elementVisible = 0;
    rowElement = UiElement_FindById(rowElements, 0xa);
    if (window->contentMode == 1) {
        UiList *listSelection = window->previewList;
        s32 linearIndex;
        if (listSelection == 0) {
            linearIndex = 0;
        } else {
            linearIndex = listSelection->columnCount * (listSelection->scrollRow + listSelection->cursorRow) + (listSelection->scrollColumn + listSelection->cursorColumn);
        }
        if (rowIndex == linearIndex) {
            elementVisible = 1;
        }
        if (window->viewFlags.textRowVisibilityRequest) {
            elementVisible = 0;
        }
    }
    if (window->viewFlags.contentElementsHidden) {
        elementVisible = 0;
    }
    UiElement_SetVisibleWithChildren(rowElement, elementVisible);
    return 1;
}
