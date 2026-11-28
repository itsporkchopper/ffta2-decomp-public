#include "types.h"

typedef struct UiListSelectedMarkerPrefixView {
    u8 pad1[0x7c];
    u8 *rowRenderObject;
    u8 pad2[0x1e];
    s16 columnCount;
    s16 fa0;
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
} UiListSelectedMarkerPrefixView;

typedef struct UiListMarkerImagePrefixView {
    u8 pad[8];
    u32 f8;
} UiListMarkerImagePrefixView;

extern void UiElement_SetVisibleWithChildren(void *element, u32 visible);
extern UiListMarkerImagePrefixView *UiElement_GetFollowingElement(void *element, s32 followingIndex);
extern u32 UiImage_GetDescriptorTextureRectIndex(UiListMarkerImagePrefixView *imageElement);
extern void UiImage_SetTextureRectIndex(UiListMarkerImagePrefixView *imageElement, u32 textureRectIndex);

static inline s32 pos(UiListSelectedMarkerPrefixView *listWidget)
{
    if (listWidget == 0) {
        return 0;
    }
    return listWidget->columnCount * (listWidget->scrollRow + listWidget->cursorRow) + (listWidget->scrollColumn + listWidget->cursorColumn);
}

void UiList_UpdateSelectedRowMarker(UiListSelectedMarkerPrefixView *listWidget, s32 unused, s32 itemIndex)
{
    u8 *rowRenderObject = listWidget != 0 ? listWidget->rowRenderObject : 0;
    u32 v = 0;
    u8 *elementStorage;
    void *selectionMarkerRoot;
    UiListMarkerImagePrefixView *imageElement;

    if (itemIndex == pos(listWidget)) {
        v = 1;
    }
    elementStorage = rowRenderObject + 0x24;
    selectionMarkerRoot = elementStorage != 0 ? **(void ***)(rowRenderObject + 0x28) : 0;
    UiElement_SetVisibleWithChildren(selectionMarkerRoot, v);
    imageElement = UiElement_GetFollowingElement(selectionMarkerRoot, 3);
    v = UiImage_GetDescriptorTextureRectIndex(imageElement);
    if (itemIndex == pos(listWidget)) {
        v = (u8)(v + 1);
    }
    UiImage_SetTextureRectIndex(imageElement, v);
    imageElement->f8 |= 0x400000;
}
