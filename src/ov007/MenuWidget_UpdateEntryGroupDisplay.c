#include "menu_widget_kinds.h"

extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiText_SetMessage(UiElement *textElement, u32 messageId, u32 b);
extern void UiText_Clear(UiElement *textElement);
extern void UiImage_QueueTextureUpload(UiElement *image, u32 uploadIndex, u32 sourceAddress, u32 byteCount);
extern void UiImage_SetPaletteIndex(UiElement *imageElement, u32 paletteIndex);
extern void UiImage_SetTextureRectIndex(UiElement *imageElement, u32 textureRectIndex);
extern void UiElement_SetVisibleWithChildren(UiElement *element, u8 visible);
extern void UiNumber_SetValue(UiElement *numberElement, u32 formatFlags, u32 value);

#define WINDOW_ELEMENT(id) UiElement_FindById(&window->widget.object.elementStorage, id)

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
void MenuWidget_UpdateEntryGroupDisplay(MenuWidgetContentLists *window, s32 mode, u8 *displayLayout, u8 *displayStorage, s32 flag)
{
    u8 *rowDescriptors;
    UiElement *o;
    UiElement *iconElement;
    UiElement *textElement;
    UiElement *numberElement;
    u16 messageId;
    u8 paletteIndex;
    s32 visible;
    s32 i;
    s32 rowOffset;

    o = WINDOW_ELEMENT(*(u16 *)displayLayout);
    if (flag != 0) {
        UiText_SetMessage(o, *(u16 *)(displayLayout + 2), 0);
    } else {
        UiText_Clear(o);
    }
    i = 0;
    goto cond;
body:
    rowDescriptors = displayLayout + 8;
    rowOffset = i * 10;
    if (*(u16 *)(rowDescriptors + rowOffset) == 0xffff) return;
    iconElement = WINDOW_ELEMENT(*(u16 *)(rowDescriptors + rowOffset));
    textElement = WINDOW_ELEMENT(*(u16 *)(displayLayout + rowOffset + 0xa));
    numberElement = WINDOW_ELEMENT(*(u16 *)(displayLayout + rowOffset + 0xc));
    visible = 1;
    if (i < displayStorage[0]) {
        switch (mode) {
        case 0:
            paletteIndex = window->entryGroupIconPaletteIndices[i];
            UiImage_QueueTextureUpload(iconElement, (u8)i, (u32)window->iconTextureBuffer + (i + 4) * 0x80, 0x80);
            UiImage_SetPaletteIndex(iconElement, paletteIndex);
            UiImage_SetTextureRectIndex(iconElement, (u8)i);
            messageId = (u16)(*(u16 *)(displayLayout + 4) + *(u16 *)(displayStorage + i * 4 + 2));
            break;
        case 1:
            messageId = 0xffff;
            o = WINDOW_ELEMENT(*(u16 *)(displayLayout + rowOffset + 0xe));
            iconElement->visible = (flag != 0) ? visible : 0;
            if (flag != 0) {
                paletteIndex = 8;
                if ((displayStorage + i * 4)[4] != 0) {
                    paletteIndex = 0xb;
                }
                UiImage_SetPaletteIndex(o, paletteIndex);
            }
            o = WINDOW_ELEMENT(*(u16 *)(displayLayout + rowOffset + 0x10));
            UiElement_SetVisibleWithChildren(o, ((displayStorage + i * 4)[4] != 0 && flag != 0) ? 1 : 0);
            break;
        case 2:
            visible = 0;
            messageId = (u16)(*(u16 *)(displayLayout + 4) + *(u16 *)(displayStorage + i * 4 + 2));
            break;
        }
    } else {
        visible = 0;
        messageId = 0x4281;
    }
    iconElement->visible = visible;
    if (flag != 0 && messageId != 0xffff) {
        UiText_SetMessage(textElement, messageId, 0);
    } else {
        UiText_Clear(textElement);
    }
    visible = 1;
    if ((displayStorage + i * 4)[4] == 0) {
        visible = 0;
    } else if ((displayStorage + i * 4)[4] == 0xff) {
        visible = 0;
    }
    UiElement_SetVisibleWithChildren(numberElement, visible);
    if (visible != 0) {
        UiNumber_SetValue(numberElement, 0, (displayStorage + i * 4)[4]);
    }
    i++;
cond:
    if (i < displayLayout[6]) goto body;
}
