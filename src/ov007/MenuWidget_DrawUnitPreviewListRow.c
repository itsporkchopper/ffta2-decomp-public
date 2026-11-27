#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"
typedef struct {
    u32 p0[2];
    u32 pad : 22;
    u32 visible : 1;
    u32 pad2 : 9;
    s16 x;
    s16 y;
} MenuWidgetPreviewElementAccess;
typedef struct {
    u16 entryId;
    u8 messageOffset;
    u8 indicatorCount;
    u8 imageVariantThreshold;
    u8 pad5[3];
    u32 unitResourceKey;
} MenuWidgetEntryPreviewPrefix;
typedef struct {
    u8 pad[0x9e];
    s16 columnCount;
    u8 pad2[2];
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
} MenuWidgetListSelectionAccess;
typedef struct {
    u8 pad[0x1c];
    s16 x;
    s16 y;
} MenuWidgetListOriginAccess;
typedef struct {
    u8 pad[0x1c];
    s16 f1c;
    s16 f1e;
    u8 pad2[0x80 - 0x20];
    s32 ready : 1;
    u8 contentMode;
    u8 pad3;
    u8 menuKind;
    u8 pageView;
    u8 pad4[0x2ec - 0x88];
    u32 f0 : 1;
    s32 contentViewEnabled : 1;
    s32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    s32 contentElementsHidden : 1;
    u8 pad5[0x309 - 0x2f0];
    u8 previewCount;
    u8 pad6[0x30c - 0x30a];
    s16 mapViewX;
    s16 mapViewY;
    u16 f310;
    u16 rowStepY;
    MenuWidgetEntryPreviewPrefix ents[1];
} MenuWidgetUnitPreviewRowAccess;
typedef struct {
    u8 pad[0x20];
    s16 renderX;
    s16 renderY;
    u16 renderDepth;
} MenuWidgetPreviewRenderAccess;
extern u16 gMenuWidgetUnitPreviewIndicatorElementIds[];
extern u8 gMenuWidgetResourceSource[];
extern MenuWidgetPreviewElementAccess *UiElement_FindById(void *elements, u32 elementId);
extern void UiElement_SetVisibleWithChildren(void *element, u8 visible);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern void UiText_SetMessage(void *textElement, u32 messageId, u32 c);
extern void UiNumber_SetValue(void *numberElement, u32 formatFlags, u32 value);
extern u32 MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(u32 entryId);
extern MenuWidgetPreviewRenderAccess *UnitActor_GetRenderInstanceByUnit(u32 unit);
extern u32 Msg_GetString(u32 messageId, u32 stringOut, void *c);
extern u32 Text_GetSizeWithTerminator(u32 encodedText);
extern void Text_ConcatFirstSegments(void *destination, u32 firstText, u32 secondText);
extern void UiText_SetString(void *textElement, u32 encodedText, u32 c);
extern void UiImage_SetTextureRectIndex(void *imageElement, u32 rectIndex);

u32 MenuWidget_DrawUnitPreviewListRow(MenuWidgetUnitPreviewRowAccess *window, void *rowElements, u32 c, s32 rowIndex) {
    MenuWidgetPreviewElementAccess *unitTextAnchor;
    MenuWidgetPreviewElementAccess *sp0;
    u32 sp8;
    MenuWidgetEntryPreviewPrefix *entry;
    MenuWidgetPreviewElementAccess *r5;
    MenuWidgetPreviewElementAccess *textElement;
    MenuWidgetPreviewElementAccess *emptyTextAnchor;
    u32 r7;
    s32 indicatorIndex;
    if (!window->contentViewEnabled) {
        return 0;
    }
    if (window->pageView != 3) {
        return 0;
    }
    entry = 0;
    if (rowIndex < window->previewCount) {
        entry = (MenuWidgetEntryPreviewPrefix *)((u8 *)window + 0x314 + rowIndex * 0x20);
    }
    unitTextAnchor = UiElement_FindById(rowElements, 0x20);
    unitTextAnchor->visible = 0;
    emptyTextAnchor = UiElement_FindById(rowElements, 0x21);
    emptyTextAnchor->visible = 0;
    textElement = UiElement_FindById(rowElements, 0x17);
    { u32 nameTextVisible; switch (window->contentElementsHidden) { default: nameTextVisible = 0; break; case 0: nameTextVisible = 1; } textElement->visible = nameTextVisible; }
    sp0 = UiElement_FindById(rowElements, 0);
    r7 = entry ? 1 : 0;
    if (window->contentElementsHidden) {
        r7 = 0;
    }
    UiElement_SetVisibleWithChildren(sp0, r7);
    r7 = 0;
    r5 = UiElement_FindById(rowElements, 0x13);
    sp0 = UiElement_FindById(rowElements, 0x14);
    if (entry != 0) {
        if (entry->unitResourceKey != 0) {
            textElement->x = unitTextAnchor->x;
            textElement->y = unitTextAnchor->y;
            UiText_SetMessage(textElement, (u16)Unit_GetProperty(entry->unitResourceKey, 9), r7);
            UiNumber_SetValue(sp0, r7, Unit_GetProperty(entry->unitResourceKey, 0xe));
            r7 = 1;
        } else {
            textElement->x = emptyTextAnchor->x;
            textElement->y = emptyTextAnchor->y;
            if (MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(entry->entryId) != 0) {
                UiText_SetMessage(textElement, 0x430f, r7);
            } else if (gMenuWidgetResourceSource[0] == 2) {
                UiText_SetMessage(textElement, 0x42a3, r7);
            } else {
                textElement->visible = 0;
            }
        }
    }
    if (window->contentElementsHidden) {
        r7 = 0;
    }
    r5->visible = r7;
    if (r7 == 0) {
        UiElement_SetVisibleWithChildren(sp0, r7);
    }
    if (entry != 0 && ((u32 *)((u8 *)window + 0x394))[rowIndex] != 0) {
        MenuWidgetPreviewRenderAccess *renderInstance = UnitActor_GetRenderInstanceByUnit(((u32 *)((u8 *)window + 0x394))[rowIndex]);
        MenuWidgetListOriginAccess *listOrigin = *(MenuWidgetListOriginAccess **)((u8 *)window + 0x3f0);
        s32 previewRenderX = window->mapViewX + listOrigin->x;
        if (rowIndex % 2 == 0) previewRenderX += 0xe;
        else previewRenderX += 0x14;
        renderInstance->renderX = previewRenderX;
        renderInstance->renderY = window->mapViewY + listOrigin->y + window->rowStepY * (rowIndex + 1) - 0x10;
        if (window->ready) {
            renderInstance->renderDepth = rowIndex;
        } else {
            renderInstance->renderDepth = 0;
        }
    }
    r5 = 0;
    if (entry != 0 && window->menuKind == 5) {
        if (MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(entry->entryId) == 0) {
            r5 = (MenuWidgetPreviewElementAccess *)1;
        }
    }
    r7 = 0;
    textElement = UiElement_FindById(rowElements, 0x18);
    if (entry != 0) {
        u32 prefixString, entryString, n5, entryStringSize;
        if (r5) {
            prefixString = Msg_GetString(0x42a2, 0, &sp8);
        } else {
            prefixString = Msg_GetString(0x42a4, 0, &sp8);
        }
        entryString = Msg_GetString((u16)(entry->messageOffset + 0xfa0), 0, 0);
        r5 = (MenuWidgetPreviewElementAccess *)Text_GetSizeWithTerminator(prefixString);
        entryStringSize = Text_GetSizeWithTerminator(entryString);
        if ((u32)r5 + entryStringSize > 0x3e) {
            UiText_SetString(textElement, prefixString, sp8);
        } else {
            Text_ConcatFirstSegments((u8 *)window + 0x3a4, prefixString, entryString);
            UiText_SetString(textElement, (u8 *)window + 0x3a4, sp8);
        }
        r7 = 1;
    }
    if (window->contentElementsHidden) {
        r7 = 0;
    }
    textElement->visible = r7;
    sp0 = UiElement_FindById(rowElements, 0x19);
    r7 = entry ? 1 : 0;
    if (window->contentElementsHidden) {
        r7 = 0;
    }
    UiElement_SetVisibleWithChildren(sp0, r7);
    if (entry != 0) {
        indicatorIndex = 0;
        goto cond;
    body:
        r5 = UiElement_FindById(rowElements, gMenuWidgetUnitPreviewIndicatorElementIds[indicatorIndex]);
        r7 = 0;
        if (indicatorIndex < entry->indicatorCount) {
            UiImage_SetTextureRectIndex(r5, indicatorIndex < entry->imageVariantThreshold ? 0x44 : 0x45);
            r7 = 1;
        }
        if (window->contentElementsHidden) {
            r7 = 0;
        }
        r5->visible = r7;
        indicatorIndex++;
    cond:
        if (indicatorIndex < 6) goto body;
    }
    r7 = 0;
    sp0 = UiElement_FindById(rowElements, 0xa);
    if (window->contentMode == 1) {
        MenuWidgetListSelectionAccess *listSelection = *(MenuWidgetListSelectionAccess **)((u8 *)window + 0x3f0);
        s32 linearIndex;
        if (listSelection == 0) {
            linearIndex = 0;
        } else {
            linearIndex = listSelection->columnCount * (listSelection->scrollRow + listSelection->cursorRow) + (listSelection->scrollColumn + listSelection->cursorColumn);
        }
        if (rowIndex == linearIndex) {
            r7 = 1;
        }
        if (window->f2) {
            r7 = 0;
        }
    }
    if (window->contentElementsHidden) {
        r7 = 0;
    }
    UiElement_SetVisibleWithChildren(sp0, r7);
    return 1;
}
