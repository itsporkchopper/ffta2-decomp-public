#include "ui_transition_preset.h"
#include "menu_widget_kinds.h"

typedef struct MenuWidgetListHostTransitionFlags { s32 skipShowTransition : 1; s32 skipHideTransition : 1; } MenuWidgetListHostTransitionFlags;
typedef struct MenuWidgetListHostInitArguments { u32 layoutResource; MenuWidgetListHostTransitionFlags transitionFlags; } MenuWidgetListHostInitArguments;

extern const UiTransitionPreset gMenuWidgetListHostTransitions;
extern void MenuWidget_NoOpListRowDraw();
extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResource, u32 layoutId, MenuWidgetListHost *parentObject);
extern UiChildListElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiList_SetItemDrawCallback(UiList *listState, void *drawCallback);
extern void UiObj_SetRect(MenuWidgetListHost *window, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(MenuWidgetListHost *window, UiTransitionPreset *transitionDescriptors);
extern void UiObj_ShowTree(MenuWidgetListHost *window);
extern void UiElement_ApplyStoredImageListAttributes(void *window, u32 attributeMode, u32 attributeValue);
extern void UiObj_HideTree(MenuWidgetListHost *window);
extern void UiObj_Destroy(MenuWidgetListHost *window);
extern s32 Stub_ReturnZero(MenuWidgetListHost *p, u32 v);
extern void Map_SetLayerDrawingEnabled(u32 enabled);
extern void Scene3D_SetBackdropDrawingEnabled(u32 enabled);
extern void Scene3D_SetWeatherDrawingEnabled(u32 enabled);
extern u32 MenuWidget_AreCompositeListElementsVisible(void);

s32 MenuWidget_HandleListHostMessage(MenuWidgetListHost *window, u32 *message)
{
    MenuWidgetLifecycleFlags *lifecycleFlags = &window->widget.lifecycleFlags;
    switch (message[0]) {
    case 1: {
        MenuWidgetListHostInitArguments *initializationArgs = (MenuWidgetListHostInitArguments *)message[1];
        UiLayoutHeader *layoutRect;
        UiChildListElement *listElement;
        UiTransitionPreset transitionDescriptors;
        UiObj *listChildWindow;
        u32 layoutResource;
        window->widget.kind = MENU_WIDGET_KIND_LIST_HOST;
        layoutResource = initializationArgs->layoutResource;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&window->widget.object.elementStorage, layoutResource, 0, window);
        }
        listElement = UiElement_FindById(&window->widget.object.elementStorage, 7);
        window->list = (UiList *)listElement->childList;
        window->listRowCount = window->list->rowCount;
        window->listColumnCount = window->list->columnCount;
        window->listElementX = listElement->header.x;
        window->listElementY = listElement->header.y;
        window->listElementWidth = listElement->header.widthBits;
        window->listElementHeight = listElement->header.heightBits;
        UiList_SetItemDrawCallback(window->list, MenuWidget_NoOpListRowDraw);
        window->widget.lifecycleWord = 0;
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        transitionDescriptors = gMenuWidgetListHostTransitions;
        if (initializationArgs->transitionFlags.skipShowTransition) {
            transitionDescriptors.slots[0].durationFrames = 0;
        }
        if (initializationArgs->transitionFlags.skipHideTransition) {
            transitionDescriptors.slots[1].durationFrames = 0;
        }
        UiObj_ConfigureTransitions(window, &transitionDescriptors);
        UiObj_ShowTree(window);
        if (window->list != 0) {
            listChildWindow = window->list->renderObject;
        } else {
            listChildWindow = 0;
        }
        if (window != 0) {
            window->widget.object.renderDepthBase = 0xbb80;
        }
        if (listChildWindow != 0) {
            listChildWindow->renderDepthBase = 0xbb80;
        }
        UiElement_ApplyStoredImageListAttributes(window, 0, 0);
        UiElement_ApplyStoredImageListAttributes(listChildWindow, 0, 0);
        break;
    }
    case 5:
        lifecycleFlags->ready = 1;
        Map_SetLayerDrawingEnabled(0);
        Scene3D_SetBackdropDrawingEnabled(0);
        Scene3D_SetWeatherDrawingEnabled(0);
        break;
    case 8: {
        u32 listImagesVisible = MenuWidget_AreCompositeListElementsVisible();
        UiElementStorage *elementStorage = &window->widget.object.elementStorage;
        u32 elementIndex = 0;
        goto cond;
body: {
            UiElement *elementFlags;
            if (elementStorage != 0) {
                elementFlags = window->widget.object.elementStorage.elements[elementIndex];
            } else {
                elementFlags = 0;
            }
            elementIndex++;
            if (elementFlags->kind == 2) {
                elementFlags->visible = listImagesVisible;
            }
        }
cond:
        if (elementIndex < window->widget.object.elementStorage.elementCount) goto body;
        if (lifecycleFlags->closeRequested) {
            UiObj_HideTree(window);
            lifecycleFlags->closeRequested = 0;
        }
        break;
    }
    case 4:
        Map_SetLayerDrawingEnabled(1);
        Scene3D_SetBackdropDrawingEnabled(1);
        Scene3D_SetWeatherDrawingEnabled(1);
        break;
    case 6:
        lifecycleFlags->closed = 1;
        if (lifecycleFlags->destroyWhenClosed) {
            UiObj_Destroy(window);
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

const UiTransitionPreset gMenuWidgetListHostTransitions = {{
    { 8, 0, 0, 1, 0 },
    { 8, 0, 0, 1, 0 },
}};
