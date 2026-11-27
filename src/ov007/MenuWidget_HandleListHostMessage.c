#include "types.h"

typedef struct MenuWidgetListHostLifecycleFlags { s32 ready : 1; s32 closeRequested : 1; s32 f2 : 1; s32 closed : 1; s32 destroyWhenClosed : 1; } MenuWidgetListHostLifecycleFlags;
typedef struct MenuWidgetListHostTransitionPair { u16 descriptorStorage[8]; } MenuWidgetListHostTransitionPair;
typedef struct MenuWidgetListHostTransitionFlags { s32 skipShowTransition : 1; s32 skipHideTransition : 1; } MenuWidgetListHostTransitionFlags;
typedef struct MenuWidgetListHostInitArguments { u32 layoutResource; MenuWidgetListHostTransitionFlags transitionFlags; } MenuWidgetListHostInitArguments;
typedef struct MenuWidgetListHostLayoutRectView { u8 pad[4]; s16 x; s16 y; u16 width; u16 height; } MenuWidgetListHostLayoutRectView;
typedef struct MenuWidgetListHostListElementView { u8 pad[0xc]; s16 x; s16 y; u16 width; u16 height; u32 listStateAddress; } MenuWidgetListHostListElementView;
typedef struct MenuWidgetListHostRenderPrefixView { u8 pad[0x70]; u32 f70; u32 f74; u32 f78; u32 f7c; } MenuWidgetListHostRenderPrefixView;
typedef struct MenuWidgetListHostElementFlagsView { u32 pad0[2]; u32 pad : 19; u32 elementKind : 3; u32 visible : 1; } MenuWidgetListHostElementFlagsView;

extern MenuWidgetListHostTransitionPair gMenuWidgetListHostTransitions;
extern void MenuWidget_NoOpListRowDraw();
extern MenuWidgetListHostLayoutRectView *UiElements_BuildFromLayout(u8 *elementStorage, u32 layoutResource, u32 layoutId, u8 *parentObject);
extern MenuWidgetListHostListElementView *UiElement_FindById(u8 *elementStorage, u32 elementId);
extern void UiList_SetItemDrawCallback(u32 listState, void *drawCallback);
extern void UiObj_SetRect(u8 *window, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(u8 *window, MenuWidgetListHostTransitionPair *transitionDescriptors);
extern void UiObj_ShowTree(u8 *window);
extern void UiElement_ApplyStoredImageListAttributes(void *window, u32 attributeMode, u32 attributeValue);
extern void UiObj_HideTree(u8 *window);
extern void UiObj_Destroy(u8 *window);
extern s32 Stub_ReturnZero(u8 *p, u32 v);
extern void Map_SetLayerDrawingEnabled(u32 enabled);
extern void Scene3D_SetBackdropDrawingEnabled(u32 enabled);
extern void Scene3D_SetWeatherDrawingEnabled(u32 enabled);
extern u32 MenuWidget_AreCompositeListElementsVisible(void);

s32 MenuWidget_HandleListHostMessage(u8 *window, u32 *message)
{
    MenuWidgetListHostLifecycleFlags *lifecycleFlags = (MenuWidgetListHostLifecycleFlags *)(window + 0x80);
    switch (message[0]) {
    case 1: {
        MenuWidgetListHostInitArguments *initializationArgs = (MenuWidgetListHostInitArguments *)message[1];
        MenuWidgetListHostLayoutRectView *layoutRect;
        MenuWidgetListHostListElementView *listElement;
        MenuWidgetListHostTransitionPair transitionDescriptors;
        MenuWidgetListHostRenderPrefixView *listChildWindow;
        u32 layoutResource;
        window[0x7c] = 0xe;
        layoutResource = initializationArgs->layoutResource;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(window + 0x24, layoutResource, 0, window);
        }
        listElement = UiElement_FindById(window + 0x24, 7);
        *(u32 *)(window + 0x84) = listElement->listStateAddress;
        *(s16 *)(window + 0x88) = *(s16 *)(*(u32 *)(window + 0x84) + 0x9c);
        *(s16 *)(window + 0x8a) = *(s16 *)(*(u32 *)(window + 0x84) + 0x9e);
        *(s16 *)(window + 0x8c) = listElement->x;
        *(s16 *)(window + 0x8e) = listElement->y;
        *(u16 *)(window + 0x90) = listElement->width;
        *(u16 *)(window + 0x92) = listElement->height;
        UiList_SetItemDrawCallback(*(u32 *)(window + 0x84), MenuWidget_NoOpListRowDraw);
        *(u32 *)(window + 0x80) = 0;
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        transitionDescriptors = gMenuWidgetListHostTransitions;
        if (initializationArgs->transitionFlags.skipShowTransition) {
            transitionDescriptors.descriptorStorage[0] = 0;
        }
        if (initializationArgs->transitionFlags.skipHideTransition) {
            transitionDescriptors.descriptorStorage[4] = 0;
        }
        UiObj_ConfigureTransitions(window, &transitionDescriptors);
        UiObj_ShowTree(window);
        if (*(u32 *)(window + 0x84) != 0) {
            listChildWindow = *(MenuWidgetListHostRenderPrefixView **)(*(u32 *)(window + 0x84) + 0x7c);
        } else {
            listChildWindow = 0;
        }
        if (window != 0) {
            ((MenuWidgetListHostRenderPrefixView *)window)->f70 = 0xbb80;
        }
        if (listChildWindow != 0) {
            listChildWindow->f70 = 0xbb80;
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
        u8 *elementStorage = window + 0x24;
        u32 elementIndex = 0;
        goto cond;
body: {
            MenuWidgetListHostElementFlagsView *elementFlags;
            if (elementStorage != 0) {
                elementFlags = ((MenuWidgetListHostElementFlagsView **)*(u32 *)(window + 0x28))[elementIndex];
            } else {
                elementFlags = 0;
            }
            elementIndex++;
            if (elementFlags->elementKind == 2) {
                elementFlags->visible = listImagesVisible;
            }
        }
cond:
        if (elementIndex < *(u32 *)(window + 0x2c)) goto body;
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
