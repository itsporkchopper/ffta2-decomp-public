#include "menu_widget_kinds.h"

typedef struct MenuWidgetTransitionWords { u16 v[8]; } MenuWidgetTransitionWords;

extern MenuWidgetTransitionWords gMenuWidgetItemIconTextListTransitions;
extern u8 gMenuWidgetItemIconTextListResourceLoadDescriptor[];
extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResource, u32 layoutId, MenuWidgetItemIconTextList *parentObject);
extern u8 *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiList_SetItemDrawCallback(UiList *listState, void *drawCallback);
extern void UiText_SetMessage(u8 *textElement, u32 messageId, u32 b);
extern u8 *Mem_AllocFromHeap(u32 heapId, u32 size, u32 unusedParameter, u32 fromFront);
extern void Mem_Free(u8 *ptr);
extern void MenuWidget_PopulateItemIconTextList(MenuWidgetItemIconTextList *window, u32 entryId);
extern BOOL MenuWidget_DrawItemIconTextListItem(MenuWidgetItemIconTextList *window, u8 *elementStorage, u32 unused, s32 itemIndex);
extern u32 ResourceLoad_Start(u8 *descriptorAddress, u32 descriptorCount, MenuWidgetItemIconTextList *receiver);
extern u32 ResourceLoad_GetItemIconTexture(u32 group);
extern void ResourceLoad_RequestDestroy(u32 loadGroup);
extern void UiImage_SetTexture(u8 *imageElement, u32 texture);
extern void UiObj_SetRect(MenuWidgetItemIconTextList *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(MenuWidgetItemIconTextList *object, MenuWidgetTransitionWords *descriptors);
extern void UiObj_ShowTree(MenuWidgetItemIconTextList *treeCursor);
extern void UiObj_SetDrawPriority(MenuWidgetItemIconTextList *object, u32 drawPriority);
extern void UiObj_Destroy(MenuWidgetItemIconTextList *object);
extern void UiObj_HideTree(MenuWidgetItemIconTextList *treeCursor);
extern s32 Stub_ReturnZero(MenuWidgetItemIconTextList *p, u32 v);

s32 MenuWidget_HandleItemIconTextListMessage(MenuWidgetItemIconTextList *window, u32 *message)
{
    MenuWidgetLifecycleFlags *flags = &window->widget.lifecycleFlags;
    switch (message[0]) {
    case 1: {
        u16 *initArgs = (u16 *)message[1];
        UiLayoutHeader *layoutRect;
        UiList *rowList;
        u32 layoutResource;
        window->widget.kind = MENU_WIDGET_KIND_ITEM_ICON_TEXT_LIST;
        layoutResource = *(u32 *)(initArgs + 2);
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&window->widget.object.elementStorage, layoutResource, 4, window);
        }
        rowList = (UiList *)((UiChildListElement *)UiElement_FindById(&window->widget.object.elementStorage, 8))->childList;
        window->rowList = rowList;
        UiList_SetItemDrawCallback(rowList, MenuWidget_DrawItemIconTextListItem);
        UiText_SetMessage(UiElement_FindById(&window->widget.object.elementStorage, 9), 0x42a5, 0);
        window->iconTextureBuffer = Mem_AllocFromHeap(5, MENU_WIDGET_ITEM_ICON_TEXTURE_BUFFER_SIZE, 5, window->widget.lifecycleWord = 0);
        MenuWidget_PopulateItemIconTextList(window, initArgs[0]);
        window->resourceLoadGroup = ResourceLoad_Start(gMenuWidgetItemIconTextListResourceLoadDescriptor, 1, window);
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        break;
    }
    case 7: {
        u32 loadedResource = ResourceLoad_GetItemIconTexture(window->resourceLoadGroup);
        UiList *rowListState = window->rowList;
        UiObj *childWindow;
        MenuWidgetTransitionWords transitionWords;
        if (rowListState != 0) {
            childWindow = rowListState->renderObject;
        } else {
            childWindow = 0;
        }
        UiImage_SetTexture(UiElement_FindById(&childWindow->elementStorage, 3), loadedResource);
        transitionWords = gMenuWidgetItemIconTextListTransitions;
        UiObj_ConfigureTransitions(window, &transitionWords);
        UiObj_ShowTree(window);
        UiObj_SetDrawPriority(window, 0x63);
        if (window != 0) {
            window->widget.object.renderDepthBase = 0x4e20;
        }
        break;
    }
    case 5:
        flags->ready = 1;
        break;
    case 8:
        if (flags->closeRequested) {
            UiObj_HideTree(window);
            flags->closeRequested = 0;
        }
        break;
    case 6:
        flags->closed = 1;
        if (flags->destroyWhenClosed) {
            UiObj_Destroy(window);
        }
        break;
    case 2:
        if (window->iconTextureBuffer != 0) {
            if (window->iconTextureBuffer != 0) {
                Mem_Free(window->iconTextureBuffer);
            }
            window->iconTextureBuffer = 0;
        }
        if (window->resourceLoadGroup != 0) {
            ResourceLoad_RequestDestroy(window->resourceLoadGroup);
            window->resourceLoadGroup = 0;
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
