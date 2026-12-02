#include "ui_list.h"

typedef struct UiListMarkerImagePrefixView {
    u8 pad[8];
    u32 f8;
} UiListMarkerImagePrefixView;

extern void UiElement_SetVisibleWithChildren(void *element, u32 visible);
extern UiListMarkerImagePrefixView *UiElement_GetFollowingElement(void *element, s32 followingIndex);
extern u32 UiImage_GetDescriptorTextureRectIndex(UiListMarkerImagePrefixView *imageElement);
extern void UiImage_SetTextureRectIndex(UiListMarkerImagePrefixView *imageElement, u32 textureRectIndex);

static inline s32 pos(UiList *listWidget)
{
    if (listWidget == 0) {
        return 0;
    }
    return listWidget->columnCount * (listWidget->scrollRow + listWidget->cursorRow) + (listWidget->scrollColumn + listWidget->cursorColumn);
}

void UiList_UpdateSelectedRowMarker(UiList *listWidget, s32 unused, s32 itemIndex)
{
    UiObj *renderObject = listWidget != 0 ? listWidget->renderObject : 0;
    u32 v = 0;
    u8 *elementStorage;
    void *selectionMarkerRoot;
    UiListMarkerImagePrefixView *imageElement;

    if (itemIndex == pos(listWidget)) {
        v = 1;
    }
    elementStorage = (u8 *)&renderObject->elementStorage;
    selectionMarkerRoot = elementStorage != 0 ? *(void **)renderObject->elementStorage.elements : 0;
    UiElement_SetVisibleWithChildren(selectionMarkerRoot, v);
    imageElement = UiElement_GetFollowingElement(selectionMarkerRoot, 3);
    v = UiImage_GetDescriptorTextureRectIndex(imageElement);
    if (itemIndex == pos(listWidget)) {
        v = (u8)(v + 1);
    }
    UiImage_SetTextureRectIndex(imageElement, v);
    imageElement->f8 |= 0x400000;
}
