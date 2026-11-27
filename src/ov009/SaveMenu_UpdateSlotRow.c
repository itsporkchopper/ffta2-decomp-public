#include "types.h"

typedef struct {
    u32 summaryPresent;
    u32 w4;
    u32 w8;
    u8 textBytes[20];
    u16 h20;
    u8 pad22;
    u8 b23;
    u16 h24;
    u8 b26;
    u8 b27;
} SaveSlotSummaryAccess;

typedef struct {
    u8 pad0[0x1c];
    u32 rowDisplayEnabled;
    u32 selectedSlotIndex;
    u8 pad24[0x1ec - 0x24];
    SaveSlotSummaryAccess e[1];
} SaveMenuRowAccess;

typedef struct {
    u32 pad[2];
    u32 w8;
} UiElementAccess;

extern SaveMenuRowAccess *gSaveMenu;
extern UiElementAccess *UiElement_FindById(void *a, u32 b);
extern void UiElement_SetVisibleWithChildren(void *w, u32 v);
extern void UiNumber_SetValue(void *w, u32 a, u32 v);
extern void UiText_SetMessage(void *w, u32 s, u32 z);
extern void UiText_SetString(void *w, void *p, u32 z);
extern s32 Text_GetEncodedGlyphLimit(void);

u32 SaveMenu_UpdateSlotRow(u32 a, void *rowElements, u32 c, u32 idx)
{
    SaveMenuRowAccess *menu;
    UiElementAccess *element;
    u8 *textBytes;
    UiElementAccess *textElement;
    SaveSlotSummaryAccess *summary;
    s32 i;

    element = UiElement_FindById(rowElements, 0x5c);

    UiElement_SetVisibleWithChildren(element, 0);
    menu = gSaveMenu;
    if (menu->rowDisplayEnabled == 0) {
        return 1;
    }
    summary = &menu->e[idx];
    if (summary->summaryPresent == 0) {
        if (menu->selectedSlotIndex != idx) {
            element = UiElement_FindById(rowElements, 0x2c);
            UiElement_SetVisibleWithChildren(element, 1);
            element = UiElement_FindById(rowElements, 0x38);
            UiElement_SetVisibleWithChildren(element, 0);
        } else {
            element = UiElement_FindById(rowElements, 0x2c);
            UiElement_SetVisibleWithChildren(element, 0);
            element = UiElement_FindById(rowElements, 0x38);
            UiElement_SetVisibleWithChildren(element, 1);
        }
        element = UiElement_FindById(rowElements, 0);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x16);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x44);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x46);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x49);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x4d);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x50);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x53);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x56);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x78);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x5a);
        element->w8 &= ~0x400000;
        element = UiElement_FindById(rowElements, 0x5b);
        UiText_SetMessage(element, 0xcb8c, 0);
        element->w8 |= 0x400000;
        element = UiElement_FindById(rowElements, 0x7a);
        element->w8 &= ~0x400000;
        element = UiElement_FindById(rowElements, 0x7b);
        element->w8 &= ~0x400000;
    } else {
        if (menu->selectedSlotIndex != idx) {
            element = UiElement_FindById(rowElements, 0);
            UiElement_SetVisibleWithChildren(element, 1);
            element = UiElement_FindById(rowElements, 0x16);
            UiElement_SetVisibleWithChildren(element, 0);
        } else {
            element = UiElement_FindById(rowElements, 0);
            UiElement_SetVisibleWithChildren(element, 0);
            element = UiElement_FindById(rowElements, 0x16);
            UiElement_SetVisibleWithChildren(element, 1);
        }
        element = UiElement_FindById(rowElements, 0x2c);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x38);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x44);
        UiElement_SetVisibleWithChildren(element, 1);
        element = UiElement_FindById(rowElements, 0x46);
        UiElement_SetVisibleWithChildren(element, 1);
        element = UiElement_FindById(rowElements, 0x49);
        UiElement_SetVisibleWithChildren(element, 1);
        element = UiElement_FindById(rowElements, 0x4d);
        UiElement_SetVisibleWithChildren(element, 1);
        element = UiElement_FindById(rowElements, 0x50);
        UiElement_SetVisibleWithChildren(element, 1);
        element = UiElement_FindById(rowElements, 0x53);
        UiElement_SetVisibleWithChildren(element, 1);
        element = UiElement_FindById(rowElements, 0x56);
        UiElement_SetVisibleWithChildren(element, 1);
        element = UiElement_FindById(rowElements, 0x78);
        if (summary->h20 & 0x8000) {
            UiElement_SetVisibleWithChildren(element, 1);
        } else {
            UiElement_SetVisibleWithChildren(element, 0);
        }
        element = UiElement_FindById(rowElements, 0x5a);
        element->w8 |= 0x400000;
        UiNumber_SetValue(UiElement_FindById(rowElements, 0x49), 0, summary->h24);
        UiNumber_SetValue(UiElement_FindById(rowElements, 0x4d), 0, summary->b26);
        UiNumber_SetValue(UiElement_FindById(rowElements, 0x50), 0, summary->b27);
        UiNumber_SetValue(UiElement_FindById(rowElements, 0x53), 0, summary->w4);
        UiNumber_SetValue(UiElement_FindById(rowElements, 0x56), 0, summary->w8);
        textElement = UiElement_FindById(rowElements, 0x5a);
        i = 0;
        textBytes = summary->textBytes;
        goto cond;
    body:
        if (textBytes[i] >= Text_GetEncodedGlyphLimit()) {
            textBytes[i] = 2;
        }
        i++;
    cond:
        if (i < 20) goto body;
        summary->textBytes[19] = 0;
        UiText_SetString(textElement, summary->textBytes, 0);
        UiNumber_SetValue(UiElement_FindById(rowElements, 0x46), 0, summary->b23);
        element = UiElement_FindById(rowElements, 0x5b);
        element->w8 &= ~0x400000;
        element = UiElement_FindById(rowElements, 0x7a);
        if ((summary->h20 & 0xff) == 0) {
            element->w8 |= 0x400000;
        } else {
            element->w8 &= ~0x400000;
        }
        element = UiElement_FindById(rowElements, 0x7b);
        if ((summary->h20 & 0xff) == 1) {
            element->w8 |= 0x400000;
        } else {
            element->w8 &= ~0x400000;
        }
    }
    UiNumber_SetValue(UiElement_FindById(rowElements, 0x44), 0, idx + 1);
    return 1;
}
