#include "ui_transition_preset.h"
#include "menu_widget_grid.h"
#include "ui_list.h"

typedef struct MenuWidgetMaskedIconListTransitionFlags { s32 skipShowTransition : 1; s32 skipHideTransition : 1; } MenuWidgetMaskedIconListTransitionFlags;
typedef struct MenuWidgetMaskedIconListInitArguments { MenuWidgetEntryGridCell *cellRecords; u32 initialSelectionIndex; u32 layoutResource; UiObj *eventReceiver; MenuWidgetMaskedIconListTransitionFlags transitionFlags; } MenuWidgetMaskedIconListInitArguments;
struct UiObjectMessageHandlerPrefixView;
extern const UiTransitionPreset gMenuWidgetMaskedIconListTransitions;
extern void MenuWidget_DrawMaskedIconListItem();
extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, u32 resourceArg, u32 layoutId, MenuWidgetMaskedIconList *parentObject);
extern UiChildListElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiList_SetItemDrawCallback(UiList *listState, void *drawCallback);
extern void UiList_SetScrollAndSelection(UiList *listWidget, u32 firstVisibleIndex, u32 selectedIndex, u32 sendSelectionEvent);
extern void UiObj_SetRect(MenuWidgetMaskedIconList *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(MenuWidgetMaskedIconList *object, UiTransitionPreset *descriptors);
extern void UiObj_ShowTree(MenuWidgetMaskedIconList *treeCursor);
extern void UiElement_ApplyStoredImageListAttributes(UiObj *object, u32 attributeMode, u32 attributeValue);
extern void UiObj_HideTree(MenuWidgetMaskedIconList *treeCursor);
extern void UiObj_Destroy(MenuWidgetMaskedIconList *object);
extern s32 UiObj_CallHandler(struct UiObjectMessageHandlerPrefixView *object, void *message);
extern s32 Stub_ReturnZero(MenuWidgetMaskedIconList *p, u32 v);

s32 MenuWidget_HandleMaskedIconListMessage(MenuWidgetMaskedIconList *object, s32 *message)
{
    MenuWidgetLifecycleFlags *lifecycleFlags = &object->widget.lifecycleFlags;
    switch (message[0]) {
    case 1: {
        MenuWidgetMaskedIconListInitArguments *initializationArgs = (MenuWidgetMaskedIconListInitArguments *)message[1];
        UiLayoutHeader *layoutRect;
        UiChildListElement *listElement;
        UiTransitionPreset transitionDescriptors;
        UiObj *listChildWindow;
        u32 resourceArg;
        u32 z;
        object->widget.kind = MENU_WIDGET_KIND_MASKED_ICON_LIST;
        resourceArg = initializationArgs->layoutResource;
        if (object == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&object->widget.object.elementStorage, resourceArg, 2, object);
        }
        listElement = UiElement_FindById(&object->widget.object.elementStorage, 0);
        object->list = listElement->childList;
        UiList_SetItemDrawCallback(object->list, MenuWidget_DrawMaskedIconListItem);
        UiList_SetScrollAndSelection(object->list, 0, initializationArgs->initialSelectionIndex, 0);
        object->originX = listElement->header.x;
        object->originY = listElement->header.y;
        object->cellWidth = listElement->header.widthBits;
        object->cellHeight = listElement->header.heightBits;
        object->eventReceiver = initializationArgs->eventReceiver;
        object->widget.lifecycleWord = 0;
        object->inputWord = 0;
        object->inputFlags.inputReady = 1;
        object->inputFlags.iconsVisible = 1;
        object->cells = initializationArgs->cellRecords;
        UiObj_SetRect(object, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        transitionDescriptors = gMenuWidgetMaskedIconListTransitions;
        if (initializationArgs->transitionFlags.skipShowTransition) {
            transitionDescriptors.slots[0].durationFrames = 0;
        }
        if (initializationArgs->transitionFlags.skipHideTransition) {
            transitionDescriptors.slots[1].durationFrames = 0;
        }
        UiObj_ConfigureTransitions(object, &transitionDescriptors);
        UiObj_ShowTree(object);
        if (object->list != 0) {
            listChildWindow = object->list->renderObject;
        } else {
            listChildWindow = 0;
        }
        if (listChildWindow != 0) {
            listChildWindow->renderDepthBase = 0x9470;
        }
        UiElement_ApplyStoredImageListAttributes(listChildWindow, 1, 5);
        break;
    }
    case 5:
        lifecycleFlags->ready = 1;
        break;
    case 8:
        if (lifecycleFlags->closeRequested) {
            UiObj_HideTree(object);
            lifecycleFlags->closeRequested = 0;
        }
        break;
    case 13:
        return UiObj_CallHandler((struct UiObjectMessageHandlerPrefixView *)object->eventReceiver, message);
    case 6:
        lifecycleFlags->closed = 1;
        if (lifecycleFlags->destroyWhenClosed) {
            UiObj_Destroy(object);
        }
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}

const UiTransitionPreset gMenuWidgetMaskedIconListTransitions = {{
    { 8, 0, 0, 1, 0 },
    { 8, 0, 0, 1, 0 },
}};
