#include "ui_object.h"
typedef struct {
    UiObj base;
    u8 unk_7c[0x4]; u8 rowIndex; u8 pad81; u16 itemId; u8 pad84[0xc]; u8 iconTextureBuffer[1];
} ItemRewardRowView;
extern const u16 gUiWindowItemRewardRowElementIds[];
extern void *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiElement_SetVisibleWithChildren(void *element, u8 visible);
extern void UiImage_SetTexture(void *imageElement, void *texture);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *dst, u32 itemId);
extern void UiImage_QueueTextureUpload(void *image, u32 uploadIndex, void *sourceAddress, s32 byteCount);
extern void UiImage_SetPaletteIndex(void *imageElement, u32 paletteIndex);
extern void UiImage_SetTextureRectIndex(void *imageElement, u32 textureRectIndex);
extern void UiText_SetMessage(void *a, u32 b, s32 c);
void UiWindow_PopulateItemRewardRow(ItemRewardRowView *rowWindow, void *itemIconTexture)
{
    s32 i;
    void *iconImage;
    u32 paletteIndex;
    i = 0;
    goto cond;
body:
    UiElement_SetVisibleWithChildren(UiElement_FindById(&rowWindow->base.elementStorage, gUiWindowItemRewardRowElementIds[i]), rowWindow->rowIndex == i);
    i++;
cond:
    if (i < 3) goto body;
    iconImage = UiElement_FindById(&rowWindow->base.elementStorage, 3);
    UiImage_SetTexture(iconImage, itemIconTexture);
    paletteIndex = ItemIcon_CopyTextureAndGetPaletteIndex(rowWindow->iconTextureBuffer, rowWindow->itemId) & 0xff;
    UiImage_QueueTextureUpload(iconImage, rowWindow->rowIndex, rowWindow->iconTextureBuffer, 0x80);
    UiImage_SetPaletteIndex(iconImage, paletteIndex);
    UiImage_SetTextureRectIndex(iconImage, rowWindow->rowIndex);
    UiText_SetMessage(UiElement_FindById(&rowWindow->base.elementStorage, 4), (u16)(rowWindow->itemId + 0x2af8), 0);
}
